using Microsoft.ML;
using Microsoft.ML.AutoML;
using Microsoft.ML.Data;
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection;
using TorchSharp;
using static TorchSharp.torch;
using static TorchSharp.torch.nn;

class Program
{
    // Путь к вашему CSV
    static string DataPath = "/mnt/data/7652b02c-4a27-4c45-b9c7-af622733d775.csv"; // замените на свой путь локально

    static void Main()
    {
        var ml = new MLContext(seed: 42);

        // 1) Автоинференция столбцов
        var colInfo = ml.Auto().InferColumns(
            DataPath,
            labelColumnName: "SalePrice",
            groupColumns: false,
            separatorChar: ',',
            hasHeader: true);

        // Иногда в датасете есть Id — удалим его из признаков
        colInfo.IgnoredColumnNames.Add("Id");

        // 2) Загрузка данных по инференсу
        var loader = ml.Data.CreateTextLoader(colInfo.TextLoaderOptions);
        var fullData = loader.Load(DataPath);

        // 3) Трейн/тест
        var split = ml.Data.TrainTestSplit(fullData, testFraction: 0.2, seed: 42);
        var train = split.TrainSet;
        var test = split.TestSet;

        // 4) Препроцессинг: заполнение пропусков в числовых, one-hot-hash для категориальных, конкатенация и нормализация
        var numericCols = colInfo.NumericColumnInfo.Select(c => c.Name).ToArray();
        var catCols = colInfo.CategoricalColumnInfo.Select(c => c.Name).ToArray();

        var pipeline = ml.Transforms.ReplaceMissingValues(numericCols, replacementMode: MissingValueReplacingEstimator.ReplacementMode.Mean)
            // OneHotHashEncoding даёт фиксированный размер и устойчив к редким категориям
            .Append(ml.Transforms.Categorical.OneHotHashEncoding(catCols, numberOfBits: 15, outputKind: OneHotEncodingEstimator.OutputKind.Indicator))
            .Append(ml.Transforms.Concatenate("Features", numericCols.Concat(catCols).ToArray()))
            .Append(ml.Transforms.NormalizeMeanVariance("Features"))
            .Append(ml.Transforms.CopyColumns("Label", "SalePrice"));

        var preproc = pipeline.Fit(train);
        var trainXy = preproc.Transform(train);
        var testXy = preproc.Transform(test);

        // 5) Выуживаем размеры признаков
        var preview = trainXy.Preview(maxRows: 1);
        var featuresCol = trainXy.Schema["Features"];
        int featureSize = ((VectorDataViewType)featuresCol.Type).Size;

        Console.WriteLine($"Размер признакового пространства: {featureSize}");

        // 6) Вытаскиваем в память векторы признаков и целевые значения
        var rowsTrain = ml.Data.CreateEnumerable<FeatRow>(trainXy, reuseRowObject: false).ToList();
        var rowsTest = ml.Data.CreateEnumerable<FeatRow>(testXy, reuseRowObject: false).ToList();

        // Преобразуем в torch тензоры
        var xTrain = torch.tensor(StackTo2D(rowsTrain.Select(r => r.Features).ToArray(), featureSize));
        var yTrain = torch.tensor(rowsTrain.Select(r => r.Label).ToArray(), dtype: ScalarType.Float32).reshape(-1, 1);

        var xTest = torch.tensor(StackTo2D(rowsTest.Select(r => r.Features).ToArray(), featureSize));
        var yTest = torch.tensor(rowsTest.Select(r => r.Label).ToArray(), dtype: ScalarType.Float32).reshape(-1, 1);

        // 7) Определяем простую MLP для регрессии
        var device = torch.cuda.is_available() ? torch.CUDA : torch.CPU;
        Console.WriteLine($"Device: {device.type}");

        var model = new MLP(featureSize, new int[] { 256, 128, 64 }, 1).to(device);
        var optim = torch.optim.Adam(model.parameters(), lr: 1e-3);
        var lossFn = torch.nn.MSELoss();

        // Переносим данные на устройство
        xTrain = xTrain.to(device);
        yTrain = yTrain.to(device);
        xTest = xTest.to(device);
        yTest = yTest.to(device);

        // 8) Обучение
        int epochs = 120;
        int batchSize = 64;
        double bestVal = double.PositiveInfinity;
        int patience = 15, bad = 0;

        for (int epoch = 1; epoch <= epochs; epoch++)
        {
            model.train();
            double epochLoss = 0.0;
            foreach (var (bx, by) in Batches(xTrain, yTrain, batchSize))
            {
                optim.zero_grad();
                var pred = model.forward(bx);
                var l = lossFn.forward(pred, by);
                l.backward();
                optim.step();
                epochLoss += l.ToSingle();
                bx.Dispose(); by.Dispose(); pred.Dispose(); l.Dispose();
            }

            // Валидация
            model.eval();
            using var predVal = model.forward(xTest);
            using var mse = lossFn.forward(predVal, yTest);
            double rmse = Math.Sqrt(mse.ToSingle());

            Console.WriteLine($"Epoch {epoch:000}: train MSE ~ {epochLoss:0.000}, val RMSE = {rmse:0.00}");

            if (rmse + 1e-6 < bestVal)
            {
                bestVal = rmse; bad = 0;
                // чекпоинт в память (state_dict можно сохранить в файл при желании)
                model.save("best_mlp.pt");
            }
            else
            {
                bad++;
                if (bad >= patience)
                {
                    Console.WriteLine("Early stopping.");
                    break;
                }
            }
        }

        // 9) Финальная оценка
        model.load("best_mlp.pt");
        model.eval();
        using var preds = model.forward(xTest);
        // RMSE
        using var se = (preds - yTest).pow(2).mean();
        double finalRmse = Math.Sqrt(se.ToSingle());
        Console.WriteLine($"Final RMSE on test: {finalRmse:0.00}");

        // Пример предсказаний
        var predsCpu = preds.detach().to(torch.CPU).data<float>().ToArray();
        Console.WriteLine("Sample predictions vs. targets:");
        for (int i = 0; i < Math.Min(5, predsCpu.Length); i++)
            Console.WriteLine($"{predsCpu[i]:0} vs {rowsTest[i].Label:0}");
    }

    // Вспомогательные структуры
    public class FeatRow
    {
        [VectorType]
        public float[] Features { get; set; } = default!;
        public float Label { get; set; }
    }

    // Сборка батчей без копий
    static IEnumerable<(Tensor, Tensor)> Batches(Tensor x, Tensor y, int batch)
    {
        var n = x.shape[0];
        for (int start = 0; start < n; start += batch)
        {
            int end = Math.Min(start + batch, (int)n);
            var bx = x[start..end];
            var by = y[start..end];
            yield return (bx, by);
        }
    }

    // Склейка массивов признаков [N][D] -> float[N,D]
    static float[,] StackTo2D(float[][] rows, int dim)
    {
        int n = rows.Length;
        var mat = new float[n, dim];
        for (int i = 0; i < n; i++)
        {
            var r = rows[i];
            if (r == null || r.Length != dim)
                throw new InvalidOperationException($"Vector length mismatch at row {i}. Got {r?.Length}, expected {dim}.");
            for (int j = 0; j < dim; j++) mat[i, j] = r[j];
        }
        return mat;
    }

    // Простая трёхслойная MLP с BatchNorm и Dropout
    class MLP : Module
    {
        readonly Module seq;
        public MLP(int inputDim, int[] hidden, int outputDim) : base("mlp")
        {
            var layers = new List<Module>();
            int prev = inputDim;
            foreach (var h in hidden)
            {
                layers.Add(Linear(prev, h));
                layers.Add(BatchNorm1d(h));
                layers.Add(ReLU());
                layers.Add(Dropout(0.1));
                prev = h;
            }
            layers.Add(Linear(prev, outputDim));
            seq = Sequential(layers.ToArray());
            RegisterComponents();
        }
        public override Tensor forward(Tensor x) => seq.forward(x);
    }
}

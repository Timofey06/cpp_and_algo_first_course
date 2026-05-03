/* Sdca
Evaluating model...
Accuracy: 0,9835782195332757
F1score: 0,9381107491856677
AUC: 0,988435991479815*/

/*Sdca_GoodDataset
Evaluating model...
Accuracy: 0,9853068280034573
F1score: 0,9438943894389438
AUC: 0,9898152866242038*/

using Microsoft.ML;
using Microsoft.ML.Data;
using Microsoft.ML.Transforms.Text;

class SpamInput
{
    [LoadColumn(0)]
    public bool Label { get; set; }
    [LoadColumn(1)]
    public string Message { get; set; }
}

class SpamOutput
{
    public bool PredictedLabel { get; set; }
    public float Probability { get; set; } // 0.55 - spam, 0.45 - ham
}

internal class Program
{
    private static void Main(string[] args)
    {
        var context = new MLContext();
        const string pathToDataset =
           "C://Users//timal//Downloads//Telegram Desktop//sms_scam_detection_dataset_merged_with_lang (2).csv";
        var modelPath = "Model_BigData.zip";

        if (!File.Exists(modelPath))
        {
            var data = context.Data.LoadFromTextFile<SpamInput>(
                pathToDataset,
                separatorChar: ',',
                hasHeader: true,
                allowQuoting: true
            );

            var trainTestData = context.Data.TrainTestSplit(data, testFraction: 0.2);

            var options = new TextFeaturizingEstimator.Options
            {
                // слова: униграммы+биграммы с TF-IDF
                WordFeatureExtractor = new WordBagEstimator.Options
                {
                    NgramLength = 2,
                    UseAllLengths = true,
                    // массив длиной 2: для 1-грамм и 2-грамм
                    MaximumNgramsCount = new[] { 200_000, 200_000 },
                    Weighting = NgramExtractingEstimator.WeightingCriteria.TfIdf
                },

                // символы: 1–3-граммы с TF
                CharFeatureExtractor = new WordBagEstimator.Options
                {
                    NgramLength = 3,
                    UseAllLengths = true,
                    // массив длиной 3: для 1-, 2- и 3-грамм
                    MaximumNgramsCount = new[] { 100_000, 100_000, 100_000 },
                    Weighting = NgramExtractingEstimator.WeightingCriteria.Tf
                },

                CaseMode = TextNormalizingEstimator.CaseMode.Lower,
                KeepDiacritics = false,
                KeepNumbers = true,
                KeepPunctuations = false,
                Norm = TextFeaturizingEstimator.NormFunction.L2
            };



            var pipeline = context.Transforms.Text.FeaturizeText(
                    outputColumnName: "Features",
                    options: options,
                    inputColumnNames: ["Message"])
                .Append(context.BinaryClassification.Trainers.LightGbm(
                    labelColumnName: "Label", featureColumnName: "Features"));

            System.Console.WriteLine("Fitting model...");
            var model = pipeline.Fit(trainTestData.TrainSet);
            System.Console.WriteLine("End fit model");

            context.Model.Save(model, data.Schema, modelPath);

            System.Console.WriteLine("Evaluating model...");
            var predictions = model.Transform(trainTestData.TestSet);
            var metrics = context.BinaryClassification.Evaluate(predictions);

            System.Console.WriteLine($"Accuracy: {metrics.Accuracy}");
            System.Console.WriteLine($"F1score: {metrics.F1Score}");
            System.Console.WriteLine($"AUC: {metrics.AreaUnderRocCurve}");
        }
        else
        {
            // загружаем модель
            var model = context.Model.Load(modelPath, out _);

            // применяем модель
            var predictionEngine = context.Model.CreatePredictionEngine<SpamInput, SpamOutput>(model);


            System.Console.WriteLine("Enter a text of your letter: ");
            var text = Console.ReadLine();

            var SpamInput = new SpamInput()
            {
                Message = text
            };

            var response = predictionEngine.Predict(SpamInput);
            System.Console.WriteLine($"Predicted Label: {(response.PredictedLabel ? "spam" : "ham")}");
        }
    }
}







// using System;
// using System.IO;
// using System.Text;

// class Program
// {
//     static void Main(string[] args)
//     {
//         string inputPath = "/Users/lev/Projects/ML/SpamDetection/SMSSpamCollection.txt";  // Путь к исходному файлу
//         string outputPath = "/Users/lev/Projects/ML/SpamDetection/SMSSpamCollection(1).txt"; // Путь для сохранения результата

//         int lineCount = 0;
//         // Чтение и запись с буферизацией
//         using (var reader = new StreamReader(inputPath, Encoding.UTF8))
//         using (var writer = new StreamWriter(outputPath, false, Encoding.UTF8))
//         {
//             string line;

//             while ((line = reader.ReadLine()) != null && lineCount < 5574)
//             {
//                 string processedLine = RemoveExcessiveSpaces(line);
//                 writer.WriteLine(processedLine);
//                 lineCount++;
//             }
//         }

//         Console.WriteLine($"Обработано {lineCount} строк. Результат сохранён в {outputPath}");
//     }

//     static string RemoveExcessiveSpaces(string input)
//     {
//         if (string.IsNullOrEmpty(input))
//             return input;

//         StringBuilder sb = new StringBuilder(input.Length);
//         int spaceCount = 0;

//         foreach (char c in input)
//         {
//             if (c == ' ')
//             {
//                 spaceCount++;
//                 if (spaceCount <= 2)
//                 {
//                     sb.Append(c);
//                 }
//             }
//             else
//             {
//                 spaceCount = 0;
//                 sb.Append(c);
//             }
//         }

//         return sb.ToString();
//     }
// }
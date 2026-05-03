#include <iostream>
#include <vector>
#include <algorithm>

struct Interval {
    long long start, end, acceleration;
    long long distance;

    Interval(long long l, long long r, long long a) : start(l), end(r), acceleration(a) {
        // Расчет пройденного расстояния на данном интервале
        long long time = end - start;
        distance = (time * time * acceleration) / 2;
    }
};

int main() {
    std::cin.tie(nullptr);

    long long N;
    std::cin >> N;

    std::vector<Interval> intervals;
    intervals.reserve(N);

    long long total_distance = 0; // Накопленная дистанция
    intervals.emplace_back(0, 1, 0); // Начальный интервал для удобства 

    for (long long i = 0; i < N; ++i) {
        long long l, r, a;
        std::cin >> l >> r >> a;

        if (i == 0) total_distance = 0; // первый интервал с нулевым расстоянием
        else total_distance = intervals.back().distance;

        Interval interval(l, r, a);
        total_distance += interval.distance;

        intervals.push_back(interval);
    }

    // Сохранение пройденных дистанций в отдельный массив
    std::vector<long long> distances;
    for (const auto& interval : intervals) {
        distances.push_back(distances.empty() ? interval.distance : distances.back() + interval.distance);
    }

    long long Q;
    std::cin >> Q;

    while (Q--) {
        long long d;
        std::cin >> d;

        // Бинарный поиск по массиву distances
        auto it = lower_bound(distances.begin(), distances.end(), d);
        long long index = distance(distances.begin(), it);
        std::cout << intervals[index].end << std::endl; // печатаем время как момент конца интервала
    }

    return 0;
}

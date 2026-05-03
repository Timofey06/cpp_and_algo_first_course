#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

int CalcDots(const std::vector<double>& lefts,
    const std::vector<double>& rights) {
    int max_dots = 0;
    int cur_dots = 0;
    int left_count = 0;
    int right_count = 0;
    while (left_count != static_cast<int>(lefts.size())) {
        if (lefts[left_count] <= rights[right_count]) {
            ++cur_dots;
            ++left_count;
            if (cur_dots > max_dots) {
                max_dots = cur_dots;
            }
        }
        else {
            --cur_dots;
            ++right_count;
        }
    }
    return max_dots;
}

int main() {
    const int kSet = 15;
    const double kMax = 2000;
    const double kDiff = 0.00001;
    int dots_count;
    int dots_need;
    std::cin >> dots_count >> dots_need;
    std::vector<std::pair<double, double>> dots(dots_count);
    for (int i = 0; i < dots_count; ++i) {
        std::cin >> dots[i].first >> dots[i].second;
    }
    double min_rad = 0;
    double max_rad = kMax;
    while (max_rad - min_rad > kDiff) {
        double mid_rad = (max_rad + min_rad) / 2;
        std::vector<double> rights;
        std::vector<double> lefts;
        for (int i = 0; i < dots_count; ++i) {
            if (std::abs(dots[i].second) <= mid_rad) {
                double diff =
                    std::sqrt(std::pow(mid_rad, 2) - std::pow(dots[i].second, 2));
                lefts.push_back(dots[i].first - diff);
                rights.push_back(dots[i].first + diff);
            }
        }
        std::sort(lefts.begin(), lefts.end());
        std::sort(rights.begin(), rights.end());
        int max_dots = CalcDots(lefts, rights);
        if (max_dots >= dots_need) {
            max_rad = mid_rad;
        }
        else {
            min_rad = mid_rad;
        }
    }
    std::cout << std::fixed << std::setprecision(kSet) << max_rad;
}

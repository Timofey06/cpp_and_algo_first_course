#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

size_t MaxPointsCount(const std::vector<double>& lefts,
                const std::vector<double>& rights) {
  size_t max_points_count = 0;
  size_t current_point = 0;
  size_t count_left = 0;
  size_t count_right = 0;
  while (count_left != lefts.size()) {
    if (lefts[count_left] <= rights[count_right]) {
      ++current_point;
      ++count_left;
      max_points_count = std::max(current_point, max_points_count);
    } else {
      --current_point;
      ++count_right;
    }
  }
  return max_points_count;
}

int main() {
  const size_t kMagicPercision = 8;
  const double kMagikMaxModule = 1000;
  const double kEpsilon = 0.00001;

  size_t num;
  size_t target;
  std::cin >> num >> target;

  std::vector<std::pair<double, double>> points(num);
  for (size_t i = 0; i < num; i++) {
    std::cin >> points[i].first >> points[i].second;
  }

  double left = 0;
  double right = kMagikMaxModule;
  double mid;
  while (right - left > kEpsilon) {
    std::vector<double> lefts;
    std::vector<double> rights;
    mid = (right + left) / 2;
    for (size_t i = 0; i < num; ++i) {
      if (std::abs(points[i].second) <= mid) {
        double shift = std::sqrt(mid * mid -
                                 points[i].second * points[i].second);
        lefts.push_back(points[i].first - shift);
        rights.push_back(points[i].first + shift);
      }
    }
    std::sort(lefts.begin(), lefts.end());
    std::sort(rights.begin(), rights.end());
    int max_points_count = MaxPointsCount(lefts, rights);
    if (max_points_count >= target) {
      right = mid;
    } else {
      left = mid;
    }
  }

  std::cout << std::fixed << std::setprecision(kMagicPercision) << right;
}


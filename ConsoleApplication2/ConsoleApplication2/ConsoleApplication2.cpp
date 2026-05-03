#include <algorithm>
#include <iostream>
#include <vector>

bool Compare(const std::pair<int, int>& left,
             const std::pair<int, int>& right) {
  return left.second < right.second;
}
int main() {
  int num_of_kandadats;
  std::cin >> num_of_kandadats;
  std::vector<std::pair<int, int>> speeds_array;
  int temp;
  for (int i = 0; i < num_of_kandadats; ++i) {
    std::cin >> temp;
    speeds_array.push_back(std::pair<int, int>(i + 1, temp));
  }
  std::sort(std::begin(speeds_array), std::end(speeds_array), Compare);
  int requests_count;
  std::cin >> requests_count;
  int left_barrier;
  int right_barrier;
  int min;
  for (int i = 0; i < requests_count; ++i) {
    std::cin >> left_barrier >> right_barrier;
    int current_j = speeds_array[0].first;
    int counter = 0;
    while (current_j > left_barrier && current_j < right_barrier) {
      ++counter;
      current_j = speeds_array[counter].first;
    }
    std::cout << speeds_array[counter].second;
  }
}
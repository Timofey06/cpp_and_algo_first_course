#include <algorithm>
#include <iostream>
#include <vector>

bool CanCover(const std::vector<int>& receivers, int length,
              int count_of_lomonos) {
  int count = 0;
  int iterator = 0;
  int num_of_receivers = receivers.size();
  while (iterator < num_of_receivers) {
    count++;
    if (count > count_of_lomonos) {
      return false;
    }
    int cover_end = receivers[iterator] + length;
    iterator = std::upper_bound(receivers.begin(), receivers.end(), cover_end) -
               receivers.begin();
  }
  return count <= count_of_lomonos;
}

int main() {
  const int kMagic = 2000000001;
  int num_of_receivers;
  int count_of_lomonos;
  std::cin >> num_of_receivers >> count_of_lomonos;
  std::vector<int> receivers(num_of_receivers);
  for (int i = 0; i < num_of_receivers; i++) {
    std::cin >> receivers[i];
  }
  std::sort(receivers.begin(), receivers.end());
  int left = 0;
  int right = kMagic;
  int result = right;
  while (left <= right) {
    int mid = left + (right - left) / 2;
    if (CanCover(receivers, mid, count_of_lomonos)) {
      result = mid;
      right = mid - 1;
    } else {
      left = mid + 1;
    }
  }
  std::cout << result << std::endl;
  return 0;
}
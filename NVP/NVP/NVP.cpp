#include <cmath>
#include <iostream>
#include <vector>

int LengthOfLongestIncreasingSubsequence(const std::vector<int>& sequence) {
  int size = sequence.size();
  std::vector<int> indices(size + 1, 0);
  int max_lenght = 0;
  for (int i = 0; i < size; i++) {
    int low = 1;
    int high = max_lenght;
    while (low <= high) {
      int mid = std::ceil((low + high) / 2);
      if (sequence[indices[mid]] < sequence[i]) {
        low = mid + 1;
      } else {
        high = mid - 1;
      }
    }
    int new_lenght = low;
    indices[new_lenght] = i;
    if (new_lenght > max_lenght) {
      max_lenght = new_lenght;
    }
  }
  return max_lenght;
}

int main() {
  int num;
  std::cin >> num;
  std::vector<int> pok(num);
  for (int i = 0; i < num; i++) {
    std::cin >> pok[i];
  }
  std::cout << LengthOfLongestIncreasingSubsequence(pok);
}
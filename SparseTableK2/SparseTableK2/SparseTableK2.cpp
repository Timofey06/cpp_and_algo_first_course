#include <cmath>
#include <iostream>
#include <vector>
class SparseTable {
 public:
  SparseTable(const std::vector<int>& numbers) : numbers_(numbers) {
    int lenght = numbers_.size();
    int loglen = floor(log2(lenght));
    table_.resize(loglen + 1);
    table_[0].resize(numbers.size());
    for (size_t i = 0; i < numbers.size(); i++) {
      table_[0][i] = i;
    }

    for (int i = 1; i <= loglen; i++) {
      for (int j = 0; j + (1 << i) <= lenght; j++) {
        int shift = 1 << (i - 1);
        int num1 = table_[i - 1][j];
        int num2 = table_[i - 1][j + shift];
        int temp = num1;
        if (numbers_[num2] < numbers_[num1]) {
          temp = num2;
        }
        table_[i].push_back(temp);
      }
    }
  }
  int FindSecondMin(int left, int right) {
    return numbers_[FindSecondMinIndex(left, right)];
  }

 private:
  int FindSecondMinIndex(int left, int right) {
    int hole_ind = FindMinIndex(left, right);
    if (hole_ind == left) {
      return FindMinIndex(left + 1, right);
    }
    if (hole_ind == right) {
      return FindMinIndex(left, right - 1);
    }
    int ind1 = FindMinIndex(left, hole_ind - 1);
    int ind2 = FindMinIndex(hole_ind + 1, right);
    int result = ind1;
    if (numbers_[ind2] < numbers_[result]) {
      result = ind2;
    }
    return result;
  }
  int FindMinIndex(int left, int right) {
    int lenght = right - left + 1;
    int degree = floor(log2(lenght));
    int shift = (1 << degree);
    int ind1 = table_[degree][left];
    int ind2 = table_[degree][right - shift + 1];

    int result = ind1;
    if (numbers_[ind2] < numbers_[ind1]) {
      result = ind2;
    }
    return result;
  }
  std::vector<int> numbers_;
  std::vector<std::vector<int>> table_;
};

std::vector<int> RequestsCompiller(int requests_count,
                                   const std::vector<int>& numbers) {
  std::vector<int> result(requests_count);
  SparseTable table(numbers);
  int left;
  int right;
  for (int i = 0; i < requests_count; i++) {
    std::cin >> left >> right;
    result[i] = table.FindSecondMin(left - 1, right - 1);
  }
  return result;
}
std::vector<int> InputData() {
  int lenght;
  int requests_count;
  std::cin >> lenght >> requests_count;
  std::vector<int> numbers(lenght);
  for (int i = 0; i < lenght; i++) {
    std::cin >> numbers[i];
  }
  return RequestsCompiller(requests_count, numbers);
}
void OutputData(const std::vector<int>& numbers) {
  for (size_t i = 0; i < numbers.size(); i++) {
    std::cout << numbers[i] << "\n";
  }
}

int main() { OutputData(InputData()); }
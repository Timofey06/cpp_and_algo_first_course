#include <iostream>
#include <vector>

void ProcessTestCase(
    std::vector<int>& array,
    const std::vector<std::pair<int, std::pair<int, int>>>& operations) {
  std::vector<int> results;
  for (const auto& opp : operations) {
    if (opp.first == 1) {
      int first = opp.second.first;
      int second = opp.second.second;
      for (int i = first - 1; i < second - 1; i += 2) {
        std::swap(array[i], array[i + 1]);
      }
    } else if (opp.first == 2) {
      int aaa = opp.second.first;
      int bbb = opp.second.second;
      int sum = 0;
      for (int i = aaa - 1; i < bbb; i++) {
        sum += array[i];
      }
      results.push_back(sum);
    }
  }
  static int test_case_index = 1;
  std::cout << "Swapper " << test_case_index << ":\n";
  for (const auto& result : results) {
    std::cout << result << "\n";
  }
  test_case_index++;
}

int main() {
  while (true) {
    int num;
    int req_num;
    std::cin >> num >> req_num;
    if (num == 0 && req_num == 0) {
      break;
    }
    std::vector<int> array(num);
    for (int i = 0; i < num; ++i) {
      std::cin >> array[i];
    }
    std::vector<std::pair<int, std::pair<int, int>>> operations(req_num);
    for (int i = 0; i < req_num; ++i) {
      int type;
      int first;
      int second;
      std::cin >> type >> first >> second;
      operations[i] = std::make_pair(type, std::make_pair(first, second));
    }
    ProcessTestCase(array, operations);
  }
}
#include <iostream>
#include <vector>

int Lcis(std::vector<int> first, std::vector<int> second) {
  size_t len1 = first.size();
  size_t len2 = second.size();
  std::vector<std::vector<int>> dp(len1);
  dp[0] = std::vector<int>(len2);
  for (size_t i = 1; i < len1; ++i) {
    int best = 0;
    dp[i] = std::vector<int>(len2);
    for (size_t j = 0; j < len2; ++j) {
      dp[i][j] = dp[i - 1][j];
      if (first[i] == second[j] && dp[i - 1][j] < best + 1) {
        dp[i][j] = best + 1;
      }
      if (first[i] > second[j] && dp[i - 1][j] > best) {
        best = dp[i - 1][j];
      }
    }
  }
  size_t pos = 0;
  for (size_t j = 0; j < len2; ++j) {
    if (dp[len1 - 1][pos] < dp[len1 - 1][j]) {
      pos = j;
    }
  }
  return dp[len1 - 1][pos];
}

int main() {
  size_t first_num;
  size_t second_num;

  std::cin >> first_num >> second_num;

  std::vector<int> first(first_num);
  std::vector<int> second(second_num);

  for (size_t i = 0; i < first_num; i++) {
    std::cin >> first[i];
  }
  for (size_t i = 0; i < second_num; i++) {
    std::cin >> second[i];
  }

  std::cout << Lcis(first, second);
}
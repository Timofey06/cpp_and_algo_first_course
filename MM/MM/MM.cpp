#include <iostream>
#include <vector>
#include <algorithm>

double MaxAverage(const std::vector<int>& nums) {
    int len = nums.size();
    std::vector<std::vector<double>> dp(len, std::vector<double>(len, 0));
    for (int i = 0; i < len; ++i) {
        dp[i][i] = nums[i];
    }
    for (int length = 2; length <= len; ++length) {
        for (int i = 0; i <= len - length; ++i) {
            int end = i + length - 1;
            for (int k = i; k < end; ++k) {
                dp[i][end] = std::max(dp[i][end], (dp[i][k] + dp[k + 1][end]) / 2);
            }
        }
    }
    return dp[0][len - 1];
}

int main() {
    int num;
    std::cin >> num;
    std::vector<int> nums(num);
    for (size_t i = 0; i < num; i++) {
        std::cin >> nums[i];
    }
    double result = MaxAverage(nums);
    std::cout << result << "\n";
}

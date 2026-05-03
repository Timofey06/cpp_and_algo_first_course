#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>


int main() {
  int num_of_mandragors;
  std::cin >> num_of_mandragors;
  std::vector<double> prefix_log_sum(num_of_mandragors + 1);
  double temp;
  double prefix_sum = 0;
  prefix_log_sum[0] = 0;
  for (int i = 1; i <= num_of_mandragors; i++) {
    std::cin >> temp;
    prefix_sum += log(temp);
    prefix_log_sum[i] = prefix_sum;
  }
  const int kMagic = 7;
  int count_of_reqests;
  std::cin >> count_of_reqests;
  std::cout << std::fixed << std::setprecision(kMagic);
  for (int i = 0; i < count_of_reqests; i++) {
    int left;
    int right;
    std::cin >> left >> right;
    int count = right - left + 1;
    double sum_of_log = prefix_log_sum[right + 1] - prefix_log_sum[left];
    double middle_geometric = exp(sum_of_log / count);
    std::cout << middle_geometric << std::endl;
  }
}
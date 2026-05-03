#include <algorithm>
#include <iostream>
#include <vector>

class Graph {
 public:
  Graph(int num)
      : num_(num),
        data_(num),
        in_time_(num, -1),
        low_time_(num, -1),
        parent_(num, -1),
        visited_(num, false) {}

  void AddRoad(int first, int second, int index) {
    data_[first].push_back({second, index});
    data_[second].push_back({first, index});
  }

  void Dfs(int start) {
    static int time = 0;
    visited_[start] = true;
    in_time_[start] = low_time_[start] = time++;
    for (auto ver : data_[start]) {
      if (!visited_[ver.first]) {
        parent_[ver.first] = start;
        Dfs(ver.first);
        low_time_[start] = std::min(low_time_[start], low_time_[ver.first]);
        if (low_time_[ver.first] >= in_time_[start]) {
          bool flag = true;
          if (flag) {
            bridges_.push_back(ver.second);
          }
        }
      } else if (ver.first != parent_[start]) {
        low_time_[start] = std::min(low_time_[start], in_time_[ver.first]);
      }
    }
  }

  void FindBridges() {
    for (int i = 0; i < num_; ++i) {
      if (!visited_[i]) {
        Dfs(i);
      }
    }
  }

  const std::vector<int>& GetBridges() { return bridges_; }

 private:
  int num_;
  std::vector<std::vector<std::pair<int, int>>> data_;
  std::vector<int> in_time_;
  std::vector<int> low_time_;
  std::vector<int> parent_;
  std::vector<bool> visited_;
  std::vector<int> bridges_;
};

int main() {
  int num;
  int mum;
  std::cin >> num >> mum;
  Graph gr(num);

  for (int i = 0; i < mum; ++i) {
    int first;
    int second;
    std::cin >> first >> second;
    gr.AddRoad(first - 1, second - 1, i);
  }

  gr.FindBridges();

  std::cout << gr.GetBridges().size() << std::endl;
  for (int index : gr.GetBridges()) {
    std::cout << index + 1 << " ";
  }
}
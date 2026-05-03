#include <iostream>
#include <queue>
#include <vector>

using Lil = int;
using Pii = std::pair<Lil, Lil>;
const Lil kMaxInt = 2147483647;

Lil total_cost = 0;
std::priority_queue<Pii, std::vector<Pii>, std::greater<Pii>> pq;

void IHateThisCodestyle(auto& visited, auto& inclusion_cost, auto& min_weight,
                        auto& num) {
  for (Lil i = 0; i < num; ++i) {
    if (!visited[i] && inclusion_cost[i] < min_weight[i]) {
      min_weight[i] = inclusion_cost[i];
      pq.push({min_weight[i], i});
    }
  }
}

void InWhileWorking(auto& visited, auto& inclusion_cost, auto& min_weight,
                    auto& meeting_cost, auto& num) {
  Lil ver = pq.top().second;
  Lil current_min_weight = pq.top().first;
  pq.pop();

  if (!visited[ver]) {
    visited[ver] = true;
    total_cost += current_min_weight;
    if (ver == num) {
      IHateThisCodestyle(visited, inclusion_cost, min_weight, num);
    } else {
      for (Lil i = 0; i < num; ++i) {
        if (ver == i) {
          continue;
        }
        if (!visited[i] && meeting_cost[ver][i] < min_weight[i]) {
          min_weight[i] = meeting_cost[ver][i];
          pq.push({min_weight[i], i});
        }
      }
      if (!visited[num] && inclusion_cost[ver] < min_weight[num]) {
        min_weight[num] = inclusion_cost[ver];
        pq.push({min_weight[num], num});
      }
    }
  }
}

int main() {
  Lil num;
  std::cin >> num;
  std::vector<std::vector<Lil>> meeting_cost(num, std::vector<Lil>(num));
  for (Lil i = 0; i < num; ++i) {
    for (Lil j = 0; j < num; ++j) {
      std::cin >> meeting_cost[i][j];
    }
  }

  std::vector<Lil> inclusion_cost(num);
  for (Lil i = 0; i < num; ++i) {
    std::cin >> inclusion_cost[i];
  }
  std::vector<bool> visited(num + 1, false);
  std::vector<Lil> min_weight(num + 1, kMaxInt);
  Lil start = num;
  min_weight[start] = 0;
  pq.push({0, start});

  while (!pq.empty()) {
    InWhileWorking(visited, inclusion_cost, min_weight, meeting_cost, num);
  }
  std::cout << total_cost << std::endl;
}
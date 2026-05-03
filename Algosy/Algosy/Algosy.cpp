#include <algorithm>
#include <cstdint>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using Lil = uint32_t;

struct State {
  Lil cost;
  Lil node;
  bool operator>(const State& other) const { return cost > other.cost; }
};

class SSGraph {
 private:
  Lil size_;
  Lil up_;
  Lil down_;
  Lil input_;
  Lil output_;
  std::vector<std::vector<Lil>> portals_;
  std::unordered_map<Lil, std::vector<Lil>> portal_map_;

 public:
  const Lil kInf = 4294967295U;

  SSGraph(Lil n, Lil up, Lil down, Lil input, Lil output)
      : size_(n), up_(up), down_(down), input_(input), output_(output) {}

  void AddPortal(const std::vector<Lil>& portal) {
    portals_.push_back(portal);
    for (Lil node : portal) {
      portal_map_[node].push_back(portals_.size() - 1);
    }
  }

  Lil FindMinCost(Lil start, Lil end) {
    std::vector<Lil> dis(size_ + 1, kInf);
    dis[start] = 0;
    std::priority_queue<State, std::vector<State>, std::greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
      State current = pq.top();
      pq.pop();

      Lil cur_node = current.node;
      Lil cur_cost = current.cost;

      if (cur_node == end) {
        return cur_cost;
      }

      if (cur_cost <= dis[cur_node]) {
        WorkWithUp(cur_node, cur_cost, dis, pq);
        WorkWithDw(cur_node, cur_cost, dis, pq);
        WorkWithP(cur_node, cur_cost, dis, pq);
      }
    }
    return dis[end];
  }

  void WorkWithUp(Lil cur_node, Lil cur_cost, std::vector<Lil>& dis, auto& pq) {
    if (cur_node < size_) {
      Lil next = cur_node + 1;
      Lil new_cost = cur_cost + up_;
      if (new_cost < dis[next]) {
        dis[next] = new_cost;
        pq.push({new_cost, next});
      }
    }
  }

  void WorkWithDw(Lil cur_node, Lil cur_cost, std::vector<Lil>& dis, auto& pq) {
    if (cur_node > 1) {
      Lil prev = cur_node - 1;
      Lil new_cost = cur_cost + down_;
      if (new_cost < dis[prev]) {
        dis[prev] = new_cost;
        pq.push({new_cost, prev});
      }
    }
  }
  void WorkWithP(Lil cur_node, Lil cur_cost, std::vector<Lil>& dis, auto& pq) {
    if (portal_map_.find(cur_node) != portal_map_.end()) {
      for (Lil portal_index : portal_map_[cur_node]) {
        for (Lil ve : portals_[portal_index]) {
          if (ve != cur_node) {
            Lil new_cost = cur_cost + input_ + output_;
            if (new_cost < dis[ve]) {
              dis[ve] = new_cost;
              pq.push({new_cost, ve});
            }
          }
        }
      }
    }
  }
};

int main() {
  const Lil kNumm = 1000000;
  Lil num;
  Lil up;
  Lil down;
  Lil input;
  Lil output;
  Lil count;
  std::cin >> num >> up >> down >> input >> output >> count;
  SSGraph graph(kNumm, up, down, input, output);

  for (Lil i = 0; i < count; ++i) {
    Lil to;
    std::cin >> to;
    std::vector<Lil> portal(to);
    for (Lil j = 0; j < to; ++j) {
      std::cin >> portal[j];
    }
    graph.AddPortal(portal);
  }

  Lil result = graph.FindMinCost(1, num);
  std::cout << result << "\n";
}
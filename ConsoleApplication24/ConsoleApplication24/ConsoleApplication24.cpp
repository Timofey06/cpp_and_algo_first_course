#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

std::vector<std::vector<int>> gr;
std::vector<bool> visited;
std::vector<int> in_time;
std::vector<int> low_time;
std::vector<std::pair<int, int>> bridges;
std::vector<int> component;
int timer = 0;
int component_count = 0;

void FindBriges(int start, int parent = -1) {
  visited[start] = true;
  in_time[start] = low_time[start] = timer++;
  for (int ver : gr[start]) {
    if (ver == parent) {
      continue;
    }
    if (visited[ver]) {
      low_time[start] = std::min(low_time[start], in_time[ver]);
    } else {
      FindBriges(ver, start);
      low_time[start] = std::min(low_time[start], low_time[ver]);
      if (low_time[ver] > in_time[start]) {
        bridges.push_back({start, ver});
      }
    }
  }
}

void DfsComponents(int start, int current_cmp) {
  component[start] = current_cmp;
  for (int ver : gr[start]) {
    if (component[ver] == -1) {
      bool is_bridge = false;
      for (auto& bridge : bridges) {
        if ((bridge.first == start && bridge.second == ver) ||
            (bridge.first == ver && bridge.second == start)) {
          is_bridge = true;
          break;
        }
      }
      if (!is_bridge) {
        DfsComponents(ver, current_cmp);
      }
    }
  }
}

int main() {
  int num;
  int mum;
  std::cin >> num >> mum;

  gr = std::vector<std::vector<int>>(num);
  visited = std::vector<bool>(num, false);
  in_time = std::vector<int>(num, -1);
  low_time = std::vector<int>(num, -1);
  component = std::vector<int>(num, -1);

  for (int i = 0; i < mum; ++i) {
    int first;
    int second;
    std::cin >> first >> second;
    gr[first - 1].push_back(second - 1);
    gr[second - 1].push_back(first - 1);
  }

  for (int i = 0; i < num; ++i) {
    if (!visited[i]) {
      FindBriges(i);
    }
  }

  for (int i = 0; i < num; ++i) {
    if (component[i] == -1) {
      DfsComponents(i, component_count++);
    }
  }

  std::vector<std::set<int>> gr_cmp(component_count);
  for (auto bridge : bridges) {
    int first = component[bridge.first];
    int second = component[bridge.second];
    gr_cmp[first].insert(second);
    gr_cmp[second].insert(first);
  }

  int leafe_count = 0;
  for (int i = 0; i < component_count; ++i) {
    if (gr_cmp[i].size() == 1) {
      ++leafe_count;
    }
  }

  int ans = (leafe_count + 1) / 2;
  std::cout << ans << std::endl;
}
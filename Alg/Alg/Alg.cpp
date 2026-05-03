#include <iostream>
#include <vector>

using Lil = int;

const Lil kMaxNum = 1e5 + 5;
const Lil kLog = 20;

std::vector<Lil> tree[kMaxNum];
Lil depth[kMaxNum];
Lil up[kMaxNum][kLog];

void Dfs(Lil ver, Lil parent) {
  up[ver][0] = parent;
  for (Lil i = 1; i < kLog; ++i) {
    up[ver][i] = up[up[ver][i - 1]][i - 1];
  }
  for (Lil i : tree[ver]) {
    if (i != parent) {
      depth[i] = depth[ver] + 1;
      Dfs(i, ver);
    }
  }
}

Lil Lca(Lil first, Lil second) {
  if (depth[first] < depth[second]) {
    std::swap(first, second);
  }
  for (Lil i = kLog - 1; i >= 0; --i) {
    if (depth[first] - (1 << i) >= depth[second]) {
      first = up[first][i];
    }
  }
  if (first == second) {
    return first;
  }
  for (Lil i = kLog - 1; i >= 0; --i) {
    if (up[first][i] != up[second][i]) {
      first = up[first][i];
      second = up[second][i];
    }
  }
  return up[first][0];
}

Lil GetDistance(Lil first, Lil second) {
  Lil ancestor = Lca(first, second);
  return depth[first] + depth[second] - 2 * depth[ancestor];
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Lil num;
  std::cin >> num;
  for (Lil i = 0; i < num - 1; ++i) {
    Lil first;
    Lil second;
    std::cin >> first >> second;
    tree[first].push_back(second);
    tree[second].push_back(first);
  }

  Dfs(1, 1);

  Lil mum;
  std::cin >> mum;
  while (mum-- != 0) {
    Lil first;
    Lil second;
    std::cin >> first >> second;
    std::cout << GetDistance(first, second) << '\n';
  }
}
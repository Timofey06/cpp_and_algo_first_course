#include <iostream>
#include <vector>

std::vector<std::vector<size_t>> data;
std::vector<bool> visited;
std::vector<size_t> pairs;
const size_t kMagic = 10000;

bool IsPred(std::vector<size_t> first, std::vector<size_t> second) {
  for (size_t i = 0; i < first.size(); ++i) {
    if (first[i] > second[i]) {
      return false;
    }
  }
  return true;
}

bool Kun(size_t start) {
  for (size_t ver : data[start]) {
    if (!visited[ver]) {
      visited[ver] = true;
      if (pairs[ver] == kMagic || Kun(pairs[ver])) {
        pairs[ver] = start;
        return true;
      }
    }
  }
  return false;
}

void Dfs(size_t start) {
  visited[start] = true;

  for (size_t ver : data[start]) {
    if (!visited[ver]) {
      Dfs(ver);
    }
  }
}

void MaxVerPokr(size_t num, std::vector<size_t>& lefts) {
  std::vector<std::vector<size_t>> new_data(num);
  std::vector<bool> ignored(num, false);
  for (size_t i = 0; i < num; i++) {
    for (size_t j = 0; j < data[i].size(); ++j) {
      if (pairs[data[i][j]] == i) {
        ignored[i] = true;
        new_data[data[i][j]].push_back(i);
      } else {
        new_data[i].push_back(data[i][j]);
      }
    }
  }

  data = new_data;
  visited.assign(num, false);
  for (size_t i = 0; i < lefts.size(); ++i) {
    if (!ignored[lefts[i]]) {
      Dfs(lefts[i]);
    }
  }
}

void Output(std::vector<size_t>& lefts, std::vector<size_t>& rights) {
  std::vector<size_t> ans;
  for (size_t i = 0; i < lefts.size(); ++i) {
    if (!visited[lefts[i]]) {
      ans.push_back(lefts[i] + 1);
    }
  }
  for (size_t i = 0; i < rights.size(); ++i) {
    if (visited[rights[i]]) {
      ans.push_back(rights[i] + 1);
    }
  }

  std::cout << ans.size() << "\n";
  for (size_t i = 0; i < ans.size(); ++i) {
    std::cout << ans[i] << " ";
  }
}

int main() {
  size_t num;
  size_t kum;
  std::cin >> num >> kum;

  std::vector<size_t> lefts;
  std::vector<size_t> rights;
  std::vector<std::vector<size_t>> vectors;

  for (size_t i = 0; i < num; ++i) {
    std::vector<size_t> tmp(kum);
    for (size_t j = 0; j < kum; j++) {
      std::cin >> tmp[j];
    }
    vectors.push_back(tmp);
    size_t res = 0;
    std::cin >> res;
    if (res == 0) {
      rights.push_back(i);
    } else {
      lefts.push_back(i);
    }
  }

  data.resize(num);
  for (size_t i = 0; i < lefts.size(); ++i) {
    for (size_t j = 0; j < rights.size(); ++j) {
      if (IsPred(vectors[lefts[i]], vectors[rights[j]])) {
        data[lefts[i]].push_back(rights[j]);
      }
    }
  }

  pairs.assign(num, kMagic);
  for (size_t i = 0; i < lefts.size(); ++i) {
    visited.assign(num, false);
    Kun(lefts[i]);
  }

  MaxVerPokr(num, lefts);
  Output(lefts, rights);
}
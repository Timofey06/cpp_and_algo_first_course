#include <iostream>
#include <string>
#include <vector>

int main() {
  int num;
  int mum;
  std::cin >> num;
  std::vector<int> n_pok(num);
  for (int i = 0; i < num; i++) {
    std::cin >> n_pok[i];
  }
  std::cin >> mum;
  std::vector<int> m_pok(mum);
  for (int i = 0; i < mum; i++) {
    std::cin >> m_pok[i];
  }

  std::vector<std::pair<int, std::string>> prev(mum + 1, {0, ""});
  std::vector<std::pair<int, std::string>> curr(mum + 1, {0, ""});

  for (int i = 1; i <= num; i++) {
    for (int j = 1; j <= mum; j++) {
      curr[j].first = prev[j].first;
      curr[j].second = prev[j].second;

      if (n_pok[i - 1] == m_pok[j - 1]) {
        curr[j].first = prev[j - 1].first + 1;
        curr[j].second =
            prev[j - 1].second + std::to_string(n_pok[i - 1]) + " ";
      }
      if (curr[j - 1].first > curr[j].first) {
        curr[j].first = curr[j - 1].first;
        curr[j].second = curr[j - 1].second;
      }
    }
    prev = curr;
  }

  std::cout << curr[mum].second;
}
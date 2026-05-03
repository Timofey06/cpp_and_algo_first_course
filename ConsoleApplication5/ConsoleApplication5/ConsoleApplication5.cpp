#include <algorithm>
#include <iostream>
#include <vector>
// Функция проверяет возможно ли расставить всех ф... кого-то там в стойла 
// с заданным минимальным расстоянием
bool CanPlace(const std::vector<int>& stalls_positions_list,
              int num_of_thestrals, int min_dist) {
  int count = 1;
  int last_position = stalls_positions_list[0];
  for (size_t i = 1; i < stalls_positions_list.size(); ++i) {
    if (stalls_positions_list[i] - last_position >= min_dist) {
      ++count;
      last_position = stalls_positions_list[i];
      if (count == num_of_thestrals) {
        return true;
      }
    }
  }
  return false;
}

int main() {
  // Получаем все нужные для работы данные
  int num_of_stalls;
  int num_of_thestrals;
  std::cin >> num_of_stalls >> num_of_thestrals;
  std::vector<int> stalls_positions_list(num_of_stalls);
  for (int i = 0; i < num_of_stalls; ++i) {
    std::cin >> stalls_positions_list[i];
  }
  // Фигачим бинпоиск по минимальному расстоянию
  int left = 1;
  int right = 
      stalls_positions_list[num_of_stalls - 1] - stalls_positions_list[0];
  int result = 0;
  int mid;
  while (left <= right) {
    mid = left + (right - left) / 2;
    if (CanPlace(stalls_positions_list, num_of_thestrals, mid)) {
      result = mid;
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }
  // Кайфуем с правильного ответа
  std::cout << result << std::endl;
}
// Ну и конечно гладим котика)
/*
⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄
⠄⠄⠄⠄⠄⠄⢰⣷⡄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄
⠄⠄⠄⠄⣠⣾⣿⣿⣷⣦⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄
⠄⠄⠄⣠⣿⣿⣿⣿⣿⣿⣇⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄
⠄⠄⠄⠄⠛⠿⣿⣿⣿⣿⣿⣆⠄⠄⠄⠄⠄⣴⣿⣿⣆⠄⠄⠄
⠄⠄⠄⠄⠄⣰⣿⣿⣿⣿⣿⣿⣷⣄⠄⠄⠄⣿⣿⠛⠉⠄⠄⠄
⠄⠄⠄⠄⠄⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣄⠄⠘⣿⡆⠄⠄⠄⠄
⠄⠄⠄⠄⠄⢹⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⡄⠸⣿⡀⠄⠄⠄
⠄⠄⠄⠄⠄⠄⢻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠄⣿⡇⠄⠄⠄
⠄⠄⠄⠄⠄⠄⢸⣿⡟⣿⣿⣿⣿⣿⣿⣿⣿⡇⢀⣿⠇⠄⠄⠄
⠄⠄⠄⠄⠄⢀⣸⡿⢁⣘⣿⣿⣿⣿⣿⣿⣿⣇⣼⠋⠄⠄⠄⠄
⠄⠄⠄⠄⠄⠻⠿⠓⠿⠿⠿⠿⠿⠿⠿⠿⠿⠛⠁⠄⠄⠄⠄⠄
⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄
*/
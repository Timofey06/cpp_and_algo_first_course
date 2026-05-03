#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <vector>

const int kMaxTime = 42195;

void RunCommand(std::unordered_map<int, int>& performers,
                std::vector<int>& time_count);
void CheerCommand(const std::unordered_map<int, int>& performers,
                  const std::vector<int>& time_count);
void CommandManager(std::unordered_map<int, int>& performers,
                    std::vector<int>& time_count, const std::string& command);

int main() {
  const int kPrecision = 6;
  int count_of_requests;
  std::cin >> count_of_requests;
  std::unordered_map<int, int> performers;
  std::vector<int> time_count(kMaxTime + 1, 0);
  std::cout << std::fixed << std::setprecision(kPrecision);
  for (int i = 0; i < count_of_requests; ++i) {
    std::string command;
    std::cin >> command;
    CommandManager(performers, time_count, command);
  }
}

void RunCommand(std::unordered_map<int, int>& performers,
                std::vector<int>& time_count) {
  int performer;
  int time;
  std::cin >> performer >> time;
  auto current_performer = performers.find(performer);
  if (current_performer != performers.end()) {
    int old_time = current_performer->second;
    --time_count[old_time];
  }
  performers[performer] = time;
  ++time_count[time];
}

void CheerCommand(const std::unordered_map<int, int>& performers,
                  const std::vector<int>& time_count) {
  int performer;
  std::cin >> performer;
  auto current_performer = performers.find(performer);
  if (current_performer == performers.end()) {
    std::cout << 0.0 << "\n";
    return;
  }
  int performer_time = current_performer->second;
  int count = 0;
  for (int i = 0; i < performer_time; ++i) {
    count += time_count[i];
  }
  int total_performers = performers.size() - 1;
  double cheer_ratio = (total_performers > 0)
                           ? static_cast<double>(count) / total_performers
                           : 1.0;
  std::cout << cheer_ratio << "\n";
}

void CommandManager(std::unordered_map<int, int>& performers,
                    std::vector<int>& time_count, const std::string& command) {
  if (command == "RUN") {
    RunCommand(performers, time_count);
  } else if (command == "CHEER") {
    CheerCommand(performers, time_count);
  }
}
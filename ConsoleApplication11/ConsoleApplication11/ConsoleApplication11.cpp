#include <iostream>
#include <vector>

long long XOtT(std::vector<long long>& results, const long long& start_speed,
    const int& left_time, const int& right_time,
    const long long& acceleration) {
    long long start_position = results[(left_time + (left_time % 2)) / 2];
    long long current_speed = start_speed;
    long long current_position;
    for (long long i = 1; i < right_time - left_time + 1; ++i) {
        current_position =
            start_position + 2 * start_speed * i + acceleration * i * i;
        results[((left_time + i) % 2 + left_time + i) / 2] = current_position;

        current_speed += acceleration;
    }
    return current_speed;
}

int BinTOtX(std::vector<long long>& results, const long long& distance,
    int& max_time) {
    int left = 0;
    int right = (max_time + 1) / 2;
    int mid = (left + right) / 2;
    while (results[mid] != distance) {
        if (results[mid] > distance) {
            right = mid;
        }
        else {
            left = mid;
        }
        mid = (left + right) / 2;
        if (right - left == 1) {
            if (results[left] == distance) {
                return left * 2;
            }
            if (results[right] == distance) {
                return right * 2;
            }
            return left + right;
        }
    }
    return mid * 2;
}

int main() {
    std::vector<long long> distance_at_time = { 0 };
    const int kArraySize = 5000001;
    distance_at_time.resize(kArraySize);
    long long speed = 0;
    int num_of_intervals;
    std::cin >> num_of_intervals;
    int left_time;
    int right_time;
    int acceleration;
    int max_time = 0;
    for (int i = 0; i < num_of_intervals; ++i) {
        std::cin >> left_time >> right_time >> acceleration;
        speed = XOtT(distance_at_time, speed, left_time, right_time, acceleration);
        max_time = right_time;
    }
    if (max_time % 2 == 1) {
        distance_at_time[(max_time + 1) / 2] = 0;
    }
    int request_num;
    std::cin >> request_num;
    long long distance;
    for (int i = 0; i < request_num; ++i) {
        std::cin >> distance;
        std::cout << BinTOtX(distance_at_time, distance * 2, max_time) << std::endl;
    }
}
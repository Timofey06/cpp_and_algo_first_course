#include <iostream>

//This code is a decimal-adapted version of the code from the semenar

const size_t kDec = 10;

size_t Max(const size_t* arr, const size_t& num) {
    size_t max = arr[0];
    for (size_t i = 1; i < num; ++i) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

void CountSort(size_t* arr, const size_t& num, const size_t& mask) {
    size_t* buffer = new size_t[num] {0};
    size_t* count = new size_t[kDec] {0};
    for (size_t i = 0; i < num; ++i) {
        count[(arr[i] / mask) % kDec]++;
    }
    for (size_t i = 1; i < kDec; ++i) {
        count[i] += count[i - 1];
    }
    for (int64_t i = num - 1; i >= 0; --i) {
        buffer[count[(arr[i] / mask) % kDec] - 1] = arr[i];
        --count[(arr[i] / mask) % kDec];
    }
    for (size_t i = 0; i < num; ++i) {
        arr[i] = buffer[i];
    }
    delete[] buffer;
    delete[] count;
}

void RadixSort(size_t* arr, const size_t& num) {
    size_t max = Max(arr, num);
    for (size_t tmp = 1; max / tmp > 0; tmp *= kDec) {
        CountSort(arr, num, tmp);
    }
}

int main() {
    size_t num;
    std::cin >> num;
    size_t* arr = new size_t[num]{0};
    for (size_t i = 0; i < num; i++) {
        std::cin >> arr[i];
    }
    RadixSort(arr, num);
    for (size_t i = 0; i < num; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
    delete[] arr;
}


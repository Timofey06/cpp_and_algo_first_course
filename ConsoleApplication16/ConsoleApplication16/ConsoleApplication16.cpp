#include <cstdint>
#include <iostream>

void RadixSort(uint64_t* numbers, size_t num_of_elements) {
    const uint64_t kMaskStart = 0xFF;
    uint64_t byte_mask = kMaskStart;
    uint64_t shift = 0;
    const size_t kCountersSize = 256;
    const uint64_t kStep = 8;
    uint64_t* buffer = new uint64_t[num_of_elements]{ 0 };
    size_t* counters = new size_t[kCountersSize]{ 0 };
    for (size_t i = 0; i < kStep; ++i) {
        for (size_t j = 0; j < kCountersSize; ++j) {
            counters[j] = 0;
        }
        for (size_t j = 0; j < num_of_elements; ++j) {
            ++counters[(numbers[j] & byte_mask) >> shift];
        }
        for (size_t j = 1; j < kCountersSize; ++j) {
            counters[j] += counters[j - 1];
        }
        for (size_t j = num_of_elements; j > 0; --j) {
            uint64_t counters_index = (numbers[j - 1] & byte_mask) >> shift;
            buffer[counters[counters_index]] = numbers[j - 1];
            --counters[counters_index];
        }
        std::swap(buffer, numbers);
        shift += kStep;
        byte_mask <<= kStep;
    }
    delete[] buffer;
    delete[] counters;
}

size_t InputData(uint64_t*& numbers) {
    size_t num_of_elements;
    std::cin >> num_of_elements;
    numbers = new uint64_t[num_of_elements]{ 0 };
    for (size_t i = 0; i < num_of_elements; ++i) {
        std::cin >> numbers[i];
    }
    return num_of_elements;
}

void OutputData(uint64_t* numbers) {
    for (auto num : numbers) {
        std::cout << num << "\n";
    }
    delete[] numbers;
}

int main() {
    uint64_t* numbers;
    size_t num_of_elements = InputData(numbers);
    RadixSort(numbers, num_of_elements);
    OutputData(numbers, num_of_elements);
}

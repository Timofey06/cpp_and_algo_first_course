#include <iostream>

void RadixSort(uint64_t* array, size_t size) {
    uint64_t byte_mask = 0xFF;
    size_t shift = 0;
    const size_t kCountersSize = 256;
    uint64_t* buffer = new uint64_t[size]{0};
    size_t* counters = new size_t[kCountersSize]{0};

    for (size_t i = 0; i < 8; ++i) {
        for (size_t j = 0; j < kCountersSize; ++j) {
            counters[j] = 0;
        }
        for (size_t j = 0; j < size; ++j) {
            ++counters[(array[j] & byte_mask) >> shift];
        }
        for (size_t j = 1; j < kCountersSize; ++j) {
            counters[j] += counters[j - 1];
        }
        for (size_t j = size; j > 0; --j) {
            buffer[--counters[(array[j - 1] & byte_mask) >> shift]] = array[j - 1];
        }
        std::swap(buffer, array);
        shift += 8;
        byte_mask <<= 8;
    }
    delete[] buffer;
    delete[] counters;
}

int main() {
    size_t size;
    std::cin >> size;
    uint64_t* array = new uint64_t[size]{0};
    for (size_t i = 0; i < size; i++) {
        std::cin >> array[i];
    }
    RadixSort(array, size);
    for (size_t i = 0; i < size; i++) {
        std::cout << array[i] << "\n";
    }
    delete[] array;
}

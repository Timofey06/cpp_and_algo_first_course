#include <iostream>

class HeapOnArrayWithIndex {
    int size_;
    int capacity_;
    int* arr_;
    int* idn_;
    void SiftDown(const int& per) {
        if (size_ < per * 2) {
            return;
        }
        int ch1 = size_ > per * 2 + 1 ? per * 2 + 1 : per;
        int ch2 = size_ > per * 2 + 2 ? per * 2 + 2 : per;
        int min = arr_[ch1] < arr_[per] ? ch1 : per;
        min = arr_[ch2] < arr_[min] ? ch2 : min;
        if (min == per) {
            return;
        }
        std::swap(arr_[per], arr_[min]);
        std::swap(idn_[per], idn_[min]);
        SiftDown(min);
    }
    void SiftUp(const int& ind) {
        if (ind == 0) {
            return;
        }
        int per = (ind - 1) / 2;
        int max = arr_[ind] < arr_[per] ? per : ind;
        if (max == ind) {
            return;
        }
        std::swap(arr_[ind], arr_[max]);
        std::swap(idn_[ind], idn_[max]);
        SiftUp(max);
    }

public:
    int GetSize() const { return size_; }
    ~HeapOnArrayWithIndex() {
        delete[] arr_;
        delete[] idn_;
    }
    HeapOnArrayWithIndex(int capacity)
        : size_(0),
        capacity_(capacity),
        arr_(new int[capacity]),
        idn_(new int[capacity]) {
        for (int i = 0; i < capacity; i++) {
            arr_[i] = 0;
            idn_[i] = 0;
        }
    }
    int GetMin() const {
        if (size_ > 0) {
            return arr_[0];
        }
        throw("Куча пуста");
    }
    void Insert(const int& num, const int& idntify) {
        if (size_ < capacity_) {
            arr_[size_] = num;
            idn_[size_] = idntify;
            SiftUp(size_);
            ++size_;
            return;
        }
        throw("Переполнение кучи");
    }
    int GetMinIdentificator() const {
        if (size_ > 0) {
            return idn_[0];
        }
        throw("Куча пуста");
    }
    void DeleteMin() {
        if (size_ > 0)
        {
            std::swap(arr_[0], arr_[size_ - 1]);
            std::swap(idn_[0], idn_[size_ - 1]);
            --size_;
            SiftDown(0);
            return;
        }
        throw("Куча пуста");
    }
};

int main() {
    int num_of_array;
    int num_of_elem;
    std::cin >> num_of_array >> num_of_elem;
    HeapOnArrayWithIndex heap(num_of_array);
    int* arr = new int[num_of_array * num_of_elem] {0};
    for (int i = 0; i < num_of_array * num_of_elem; i++) {
        std::cin >> arr[i];
    }

    for (int i = 0; i < num_of_array; i++) {
        heap.Insert(arr[num_of_elem * i], i);
    }
    int tmp;
    int* count = new int[num_of_array];
    int next_elem;
    for (int i = 0; i < num_of_array; i++) {
        count[i] = 1;
    }
    for (int i = 0; i < num_of_array * num_of_elem; i++) {
        std::cout << heap.GetMin() << " ";
        tmp = heap.GetMinIdentificator();
        heap.DeleteMin();
        if (count[tmp] < num_of_elem) {
            next_elem = tmp * num_of_elem + count[tmp];
            heap.Insert(arr[next_elem], tmp);
            ++count[tmp];
        }
    }
    delete[] count;
    delete[] arr;
    while (heap.GetSize() > 0) {
        std::cout << heap.GetMin() << " ";
        heap.DeleteMin();
    }
}

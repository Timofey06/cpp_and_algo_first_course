#include <iostream>

struct StackWithMax {
private:
    int* arr_;
    int* max_;
    int lenght_;
    int capacity_;
    void Resize() {
        int* tmp = new int[lenght_ * 2];
        int* mtmp = new int[lenght_ * 2];
        for (int i = 0; i < lenght_; i++) {
            tmp[i] = arr_[i];
            mtmp[i] = max_[i];
        }
        for (int i = lenght_; i < lenght_ * 2; i++) {
            tmp[i] = 0;
            mtmp[i] = 0;
        }
        capacity_ *= 2;
        delete[] arr_;
        delete[] max_;
        arr_ = tmp;
        max_ = mtmp;
    }

public:
    StackWithMax(const int& size)
        : arr_(new int[size]),
          max_(new int[size]),
          lenght_(0),
          capacity_(size) {
        for (int i = 0; i < size; i++) {
            arr_[i] = 0;
            max_[i] = 0;
        }
    }
    ~StackWithMax() {
        delete[] arr_;
        delete[] max_;
    }
    int Top() {
        if (lenght_ > 0) {
            return arr_[lenght_ - 1];
        }
        throw("ОНО ПУСТОЕ");
    }
    int Pull() {
        if (lenght_ > 0) {
            return arr_[--lenght_];
        }
        throw("ОНО ПУСТОЕ");
    }
    void Push(const int& num) {
        if (lenght_ >= capacity_) {
            Resize();
        }
        if (lenght_ >= 0 && lenght_ < capacity_) {
            arr_[lenght_] = num;
        }
        if (lenght_ > 0) {
            max_[lenght_] = max_[lenght_ - 1];
            if (num > max_[lenght_]) {
                max_[lenght_] = num;
            }
        } else {
            max_[lenght_] = num;
        }
        ++lenght_;
    }
    int Max() {
        if (lenght_ > 0) {
            return max_[lenght_ - 1];
        }
        throw("ОНО ПУСТОЕ");
    }
    int Size() const { return lenght_; }
    void Print() {
        for (int i = 0; i < lenght_; i++) {
            std::cout << arr_[i] << " " << max_[i] << std::endl;
        }
    }
};

struct QueueWithMax {
private:
    StackWithMax input_stack_;
    StackWithMax output_stack_;
    void Shuffle() {
        while (input_stack_.Size() > 0) {
            output_stack_.Push(input_stack_.Pull());
        }
    }

public:
    QueueWithMax(const int& size) : input_stack_(size), output_stack_(size) {}
    int Pull() {
        if (output_stack_.Size() <= 0) {
            Shuffle();
        }
        return output_stack_.Pull();
    }
    void Push(const int& num) { input_stack_.Push(num); }
    int Max() {
        int tmp;
        if (input_stack_.Size() > 0) {
            tmp = input_stack_.Max();
            if (output_stack_.Size() > 0) {
                if (output_stack_.Max() > tmp) {
                    tmp = output_stack_.Max();
                }
            }
            return tmp;
        }
        return output_stack_.Max();
    }
    void Print() {
        input_stack_.Print();
        std::cout << "i" << std::endl;
        output_stack_.Print();
    }
};

struct MyArray {
private:
    int* arr_;
    int lenght_;

public:
    MyArray(const int& lenght) : arr_(new int[lenght]), lenght_(lenght) {
        for (int i = 0; i < lenght; i++) {
            arr_[i] = 0;
        }
    }
    ~MyArray() { delete[] arr_; }
    int Get(const int& ind) {
        if (ind >= 0 && ind < lenght_) {
            return arr_[ind];
        }
        throw("Так делать плохо");
    }
    void Set(const int& ind, const int& num) { arr_[ind] = num; }
    int Size() const { return lenght_; }
};
int main() {
    int size;
    std::cin >> size;
    QueueWithMax queue(size);
    MyArray arr(size);
    int tmp;
    for (int i = 0; i < size; i++) {
        std::cin >> tmp;
        arr.Set(i, tmp);
    }
    tmp = arr.Get(0);
    queue.Push(tmp);
    int requests_count;
    std::cin >> requests_count;
    char request;
    int counter = 0;
    for (int j = 0; j < requests_count; j++) {
        std::cin >> request;
        if (request == 'R') {
            ++counter;
            tmp = arr.Get(counter);
            queue.Push(tmp);
        } else {
            queue.Pull();
        }
        std::cout << queue.Max() << " ";
    }
}
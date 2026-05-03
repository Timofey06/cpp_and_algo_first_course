#include <iostream>

class RingBuffer {
private:
    int* arr_;
    size_t size_;
    size_t capacity_;
    size_t start_;
    size_t end_;

public:
    explicit RingBuffer(size_t capacity)
        : arr_(new int[capacity] {0}),
        size_(0),
        capacity_(capacity),
        start_(0),
        end_(0) {}

    ~RingBuffer() { delete[] arr_; }

    size_t Size() const { return size_; }

    bool Empty() const { return size_ > 0; }

    bool TryPush(int element) {
        if (size_ == capacity_) {
            return false;
        }
        arr_[end_] = element;
        ++end_;
        ++size_;
        end_ %= capacity_;
        return true;
    }

    bool TryPop(int* element) {
        if (size_ == 0) {
            return false;
        }
        *element = arr_[start_];
        start_++;
        --size_;
        start_ %= capacity_;
        return true;
    }
};

int main()
{
    RingBuffer arr(5);
    int res = 0;
    std::cout << arr.Empty() << std::endl;
    arr.TryPush(10);
    arr.TryPush(10);
    arr.TryPop(&res);
    arr.TryPop(&res);
    arr.TryPop(&res);
    arr.TryPop(&res);
    arr.TryPush(10);
    arr.TryPush(10);
    arr.TryPush(10);
    arr.TryPush(10);
    std::cout << arr.Empty() << std::endl;
    
    arr.TryPop(&res);
    arr.TryPop(&res);
    arr.TryPush(10);
    arr.TryPush(10);
    arr.TryPush(10);
    arr.TryPush(10);
    arr.TryPop(&res);
    arr.TryPop(&res);
    arr.TryPop(&res);
    arr.TryPop(&res); 
    arr.TryPop(&res);
    arr.TryPop(&res);
    std::cout << arr.Empty() << std::endl;
}

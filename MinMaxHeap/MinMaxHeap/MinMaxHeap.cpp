#include <iostream>

template<typename T>
struct MinMaxHeap {
private:

    T* arr_;
    size_t size_;
    size_t capacity_;
    

public:

    MinMaxHeap(size_t size) : arr_(new T[size] {0}), size_(0), capacity_(size) {}

    void GetMin() const {
        if (size_ > 0) {
            std::cout << arr_[0] << std::endl;
        }
        else {
            std::cout << "error\n";
        }
    }

    void GetMax() const {
        if (size_ > 1) {
            std::cout << arr_[1] << std::endl;
        }
        else if (size_ == 1) {
            std::cout << arr_[0] << std::endl;
        }
        else {
            std::cout << "error\n";
        }
    }

    void Size() const {
        std::cout << size_ << std::endl;
    }

    void Clear() {
        size_ = 0;
        std::cout << "ok\n";
    }

    void ExtractMin() {
        if (size_ > 0) {
            std::cout << arr_[0] << std::endl;

            std::swap(arr_[0], arr_[size_ - 1]);
            --size_;

            SiftDownMin(0);
        }
        else {
            std::cout << "error\n";
        }
    }

    void ExtractMax() {
        if (size_ > 1) {
            std::cout << arr_[1] << std::endl;

            std::swap(arr_[1], arr_[size_ - 1]);
            --size_;

            SiftDownMax(1);
        }
        else if (size_ == 1) {
            std::cout << arr_[0] << std::endl;

            std::swap(arr_[0], arr_[size_ - 1]);
            --size_;

            SiftDownMax(0);
        }
        else {
            std::cout << "error\n";
        }
    }

    void Insert(T elem) {
        if (size_ == capacity_) {
            Resize();
        }
        ++size_;
        arr_[size_ - 1] = elem;
        if (size_ > 1) {
            if ((size_ - 1) % 2 == 0) {
                if (arr_[size_ - 1] > arr_[size_ - 2]) {
                    std::swap(arr_[size_ - 1], arr_[size_ - 2]);
                    SiftUpMax(size_ - 2);
                    SiftUpMin(size_ - 1);
                }
                else {
                    SiftUpMin(size_ - 1);
                    SiftUpMax(size_ - 2);
                }
            }
            else {
                if (arr_[size_ - 1] < arr_[size_ - 2]) {
                    std::swap(arr_[size_ - 1], arr_[size_ - 2]);
                    SiftUpMin(size_ - 2);
                    SiftUpMax(size_ - 1);
                }
                else {
                    SiftUpMax(size_ - 1);
                    SiftUpMin(size_ - 2);
                }
            }
        }
        
        std::cout << "ok" << std::endl;
    }

    ~MinMaxHeap() {
        delete[] arr_;
    }
private:

    void SiftDownMin(const size_t& ind) {
        size_t per = ind;
        size_t ch1 = (ind * 2 + 2) < size_ ? ind * 2 + 2 : per;
        size_t ch2 = (ind * 2 + 4) < size_ ? ind * 2 + 4 : per;

        size_t min = per;
        if (arr_[ch1] < arr_[min]) {
            min = ch1;
        }
        if (arr_[ch2] < arr_[min]) {
            min = ch2;
        }

        if (min == per) {
            return;
        }

        std::swap(arr_[per], arr_[min]);

        SiftDownMin(min);
    }

    void SiftDownMax(const size_t& ind) {
        size_t per = ind;
        size_t ch1 = (ind * 2 + 1) < size_ ? ind * 2 + 1 : per;
        size_t ch2 = (ind * 2 + 3) < size_ ? ind * 2 + 3 : per;

        size_t min = per;
        if (arr_[ch1] < arr_[min]) {
            min = ch1;
        }
        if (arr_[ch2] < arr_[min]) {
            min = ch2;
        }

        if (min == per) {
            return;
        }

        std::swap(arr_[per], arr_[min]);

        SiftDownMax(min);
    }

    void SiftUpMin(const size_t& ind) {
        size_t ch = ind;
        size_t per = ind % 4 == 0 ? (ind - 4) / 2 : (ind - 2) / 2;

        size_t min = ch;
        if (ch == 0 || per > size_)
        {
            return;
        }
        if (arr_[per] < arr_[min]) {
            return;
        }

        std::swap(arr_[per], arr_[min]);
        
        SiftUpMin(per);
    }

    void SiftUpMax(const size_t& ind) {
        size_t ch = ind;
        size_t per = (ind - 1) % 4 == 0 ? (ind - 5) / 2 + 1 : (ind - 3) / 2 + 1;

        size_t max = ch;
        if (ch == 1 || per > size_) {
            return;
        }
        if (arr_[per] > arr_[max])
        {
            return;
        }

        std::swap(arr_[per], arr_[max]);

        SiftUpMax(per);
    }

    void Resize() {
        capacity_ *= 2;
        T* temp = new T[capacity_]{ 0 };
        for (size_t i = 0; i < size_; i++) {
            temp[i] = arr_[i];
        }
        delete[] arr_;
        arr_ = temp;
    }

    
};

template<typename T>
static void ParseCommand(MinMaxHeap<T>& heap) {
   std::string cmd;
   std::cin >> cmd;
   T dop_par;
   if (cmd[0] == 'i') {
       std::cin >> dop_par;
       heap.Insert(dop_par);
   }
   else if (cmd == "get_max") {
       heap.GetMax();
   }
   else if (cmd == "get_min") {
       heap.GetMin();
   }
   else if (cmd == "extract_max") {
       heap.ExtractMax();
   }
   else if (cmd == "extract_min") {
       heap.ExtractMin();
   }
   else if (cmd == "size") {
       heap.Size();
   }
   else if (cmd == "clear") {
       heap.Clear();
   }
   else {
       std::cout << "unknown command\n";
   }
}


int main()
{
    size_t num_of_request;
    std::cin >> num_of_request;

    MinMaxHeap<int> heap = (num_of_request);

    for (size_t i = 0; i < num_of_request; i++)
    {
        ParseCommand(heap);
    }
}


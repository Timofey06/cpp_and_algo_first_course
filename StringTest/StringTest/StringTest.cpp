#include <cstring>
#include <iostream>
#include <vector>

struct String {
private:
    size_t size_;
    size_t capacity_;
    char* arr_;

    void ReBuffered(size_t new_capacity) {
        capacity_ = new_capacity;
        char* temp = new char[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            temp[i] = arr_[i];
        }
        delete[] arr_;
        arr_ = temp;
    }

    void ReBuffered(size_t new_capacity, char character) {
        capacity_ = new_capacity;
        char* temp = new char[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            temp[i] = arr_[i];
        }
        for (size_t i = size_; i < capacity_; i++) {
            temp[i] = character;
        }
        delete[] arr_;
        arr_ = temp;
    }

    static int SpaceShip(const String& first, const String& second) {
        int res = 0;
        size_t len = first.size_;
        if (second.size_ < len) {
            len = second.size_;
        }

        for (size_t i = 0; i < len; i++) {
            if (first[i] > second[i]) {
                return 1;
            }
            if (first[i] < second[i]) {
                return -1;
            }
        }
        if (first.size_ > second.size_) {
            return -1;
        }
        if (first.size_ < second.size_) {
            return 1;
        }
        return 0;
    }

public:
    String() : size_(0), capacity_(0), arr_(nullptr) {}

    String(size_t size, char character)
        : size_(size), capacity_(size_), arr_(new char[capacity_]) {
        for (size_t i = 0; i < size_; i++) {
            arr_[i] = character;
        }
    }

    String(const char* str)
        : size_(strlen(str)), capacity_(size_), arr_(new char[capacity_]) {
        for (size_t i = 0; i < size_; i++) {
            arr_[i] = str[i];
        }
    }

    String(const String& str)
        : size_(str.size_), capacity_(str.capacity_), arr_(new char[capacity_]) {
        for (size_t i = 0; i < size_; ++i) {
            arr_[i] = str.arr_[i];
        }
    }

    String& operator=(const String& str) {
        size_ = str.size_;
        capacity_ = str.capacity_;
        delete[] arr_;
        if (str.arr_ != nullptr) {
            arr_ = new char[capacity_];
        }
        else {
            arr_ = nullptr;
        }
        for (size_t i = 0; i < size_; ++i) {
            arr_[i] = str.arr_[i];
        }
        return *this;
    }

    ~String() { delete[] arr_; }

    void Clear() { size_ = 0; }

    void PushBack(char character) {
        if (size_ >= capacity_) {
            ReBuffered(size_ > 0 ? size_ * 2 : 1);
        }
        arr_[size_] = character;
        ++size_;
    }

    void PopBack() {
        if (size_ > 0) {
            --size_;
        }
    }

    void Resize(size_t new_size) {
        if (new_size > capacity_) {
            ReBuffered(new_size);
        }
        size_ = new_size;
    }

    void Resize(size_t new_size, char character) {
        if (new_size > capacity_) {
            ReBuffered(new_size, character);
        }
        else if (new_size > size_) {
            for (size_t i = size_; i < new_size; ++i) {
                arr_[i] = character;
            }
        }
        size_ = new_size;
    }

    void Reserve(size_t new_capacity) {
        if (new_capacity > capacity_) {
            ReBuffered(new_capacity);
        }
    }

    void ShrinkToFit() {
        if (size_ != capacity_) {
            ReBuffered(size_);
        }
    }

    void Swap(String& other) {
        size_t tmp = other.capacity_;
        other.capacity_ = capacity_;
        capacity_ = tmp;

        tmp = other.size_;
        other.size_ = size_;
        size_ = tmp;

        char* temp = other.arr_;
        other.arr_ = arr_;
        arr_ = temp;
    }

    char& operator[](size_t index) { return arr_[index]; }

    const char& operator[](size_t index) const { return arr_[index]; }

    char& Front() { return arr_[0]; }

    const char& Front() const { return arr_[0]; }

    char& Back() { return arr_[size_ - 1]; }

    const char& Back() const { return arr_[size_ - 1]; }

    bool Empty() const { return size_ == 0; }

    size_t Size() const { return size_; }

    size_t Capacity() const { return capacity_; }

    char* Data() { return arr_; }

    const char* Data() const { return arr_; }

    bool operator==(const String& other) const {
        return SpaceShip(*this, other) == 0;
    }
    bool operator!=(const String& other) const {
        return SpaceShip(*this, other) != 0;
    }
    bool operator>(const String& other) const {
        return SpaceShip(*this, other) == 1;
    }
    bool operator<(const String& other) const {
        return SpaceShip(*this, other) == -1;
    }
    bool operator>=(const String& other) const {
        return SpaceShip(*this, other) != -1;
    }
    bool operator<=(const String& other) const {
        return SpaceShip(*this, other) != 1;
    }

    String operator+(const String& other) const {
        String tmp = String(size_ + other.size_, '\0');
        for (size_t i = 0; i < size_; i++) {
            tmp[i] = arr_[i];
        }
        for (size_t i = 0; i < other.size_; i++) {
            tmp[size_ + i] = other.arr_[i];
        }
        return tmp;
    }

    String& operator+=(const String& other) {
        Reserve(size_ + other.size_);
        for (size_t i = 0; i < other.size_; i++) {
            arr_[size_ + i] = other.arr_[i];
        }
        size_ += other.size_;
        return *this;
    }

    String operator*(int num) const {
        String tmp = String(size_ * num, '\0');
        for (size_t i = 0; i < size_ * num; i++) {
            tmp[i] = arr_[i % size_];
        }
        return tmp;
    }

    String& operator*=(int num) {
        Reserve(size_ * num);
        for (size_t i = size_; i < capacity_; i++) {
            arr_[i] = arr_[i % size_];
        }
        size_ = capacity_;
        return *this;
    }

    std::vector<String> Split(const String& delim = " ") {
        std::vector<String> parts = std::vector<String>();
        String tmp = String();
        for (size_t i = 0; i < size_; i++) {
            if (arr_[i] == delim[0]) {
                bool flag = true;
                size_t counter;
                for (counter = i + 1; counter < size_; counter++) {
                    if (arr_[counter] != delim[counter - i]) {
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    tmp.ShrinkToFit();
                    parts.push_back(tmp);
                    tmp = String();
                    i = counter - 1;
                }
                else {
                    tmp.PushBack(arr_[i]);
                }
            }
            else {
                tmp.PushBack(arr_[i]);
            }
        }
        tmp.ShrinkToFit();
        parts.push_back(tmp);
        return parts;
    }

    String Join(const std::vector<String>& strs) const {
        String str;
        size_t all_size = (strs.size() - 1) * size_;
        for (size_t i = 0; i < strs.size(); i++) {
            all_size += strs[i].size_;
        }
        str = String(all_size, '\0');
        str += strs[0];
        for (size_t i = 1; i < strs.size(); i++) {
            str += *this;
            str += strs[i];
        }
        return str;
    }
};

std::ostream& operator<<(std::ostream& cout, const String& str) {
    for (size_t i = 0; i < str.Size(); i++) {
        cout << str[i];
    }
    return cout;
}

std::istream& operator>>(std::istream& cin, String& str) {
    String str1 = String();
    char tmp;
    cin.get(tmp);
    while (tmp != '\n') {
        str1 += String(1, tmp);
        cin.get(tmp);
    }
    str = str1;
    return cin;
}

int main() {
    const String str = String("aboba");
    const String str2 = String("biba");
    String str3 = str + str2;

}
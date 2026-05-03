#include <cstring>
#include <iostream>
#include <vector>

struct String {
private:
    size_t size_;
    size_t capacity_;
    char* arr_;

    void ReBuffered(size_t new_capacity);

    void ReBuffered(size_t new_capacity, char character);

public:
    String();

    String(size_t size, char character);

    String(const char* str);

    String(const String& str);

    String& operator=(const String& str);

    ~String();

    void Clear();

    void PushBack(char character);

    void PopBack();

    void Resize(size_t new_size);

    void Resize(size_t new_size, char character);

    void Reserve(size_t new_capacity);

    void ShrinkToFit();

    void Swap(String& other);

    char& operator[](size_t index);

    const char& operator[](size_t index) const;

    char& Front();

    const char& Front() const;

    char& Back();

    const char& Back() const;

    bool Empty() const;

    size_t Size() const;

    size_t Capacity() const;

    char* Data();

    const char* Data() const;

    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;
    bool operator>(const String& other) const;
    bool operator<(const String& other) const;
    bool operator>=(const String& other) const;
    bool operator<=(const String& other) const;

    String operator+(const String& other) const;

    String& operator+=(const String& other);

    String operator*(int num) const;

    String& operator*=(int num);

    std::vector<String> Split(const String& delim = " ");

    String Join(const std::vector<String>& strs) const;
};

std::ostream& operator<<(std::ostream& cout, const String& str);

std::istream& operator>>(std::istream& cin, String& str);

int SpaceShip(const String& first, const String& second);
void String::ReBuffered(size_t new_capacity) {
    capacity_ = new_capacity;
    char* temp = new char[capacity_ + 1];
    temp[capacity_] = '\0';
    for (size_t i = 0; i < size_; ++i) {
        temp[i] = arr_[i];
    }
    delete[] arr_;
    arr_ = temp;
}

void String::ReBuffered(size_t new_capacity, char character) {
    capacity_ = new_capacity;
    char* temp = new char[capacity_ + 1];
    temp[capacity_] = '\0';
    for (size_t i = 0; i < size_; ++i) {
        temp[i] = arr_[i];
    }
    for (size_t i = size_; i < capacity_; i++) {
        temp[i] = character;
    }
    delete[] arr_;
    arr_ = temp;
}

String::String() : size_(0), capacity_(0), arr_(nullptr) {}

String::String(size_t size, char character)
    : size_(size), capacity_(size_), arr_(new char[capacity_ + 1]) {
    arr_[capacity_] = '\0';
    for (size_t i = 0; i < size_; i++) {
        arr_[i] = character;
    }
}

String::String(const char* str)
    : size_(strlen(str)), capacity_(size_), arr_(new char[capacity_ + 1]) {
    arr_[capacity_] = '\0';
    for (size_t i = 0; i < size_; i++) {
        arr_[i] = str[i];
    }
}

String::String(const String& str)
    : size_(str.size_),
    capacity_(str.capacity_),
    arr_(new char[capacity_ + 1]) {
    arr_[capacity_] = '\0';
    for (size_t i = 0; i < size_; ++i) {
        arr_[i] = str.arr_[i];
    }
}

String& String::operator=(const String& str) {
    size_ = str.size_;
    capacity_ = str.capacity_;
    delete[] arr_;
    if (str.arr_ != nullptr) {
        arr_ = new char[capacity_ + 1];
        arr_[capacity_] = '\0';
    }
    else {
        arr_ = nullptr;
    }
    for (size_t i = 0; i < size_; ++i) {
        arr_[i] = str.arr_[i];
    }
    return *this;
}

String::~String() { delete[] arr_; }

void String::Clear() { size_ = 0; }

void String::PushBack(char character) {
    if (size_ >= capacity_) {
        ReBuffered(size_ > 0 ? size_ * 2 : 1);
    }
    arr_[size_] = character;
    ++size_;
}

void String::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}

void String::Resize(size_t new_size) {
    if (new_size > capacity_) {
        ReBuffered(new_size);
    }
    size_ = new_size;
}

void String::Resize(size_t new_size, char character) {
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

void String::Reserve(size_t new_capacity) {
    if (new_capacity > capacity_) {
        ReBuffered(new_capacity);
    }
}

void String::ShrinkToFit() {
    if (size_ != capacity_) {
        ReBuffered(size_);
    }
}

void String::Swap(String& other) {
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

char& String::operator[](size_t index) { return arr_[index]; }

const char& String::operator[](size_t index) const { return arr_[index]; }

char& String::Front() { return arr_[0]; }

const char& String::Front() const { return arr_[0]; }

char& String::Back() { return arr_[size_ - 1]; }

const char& String::Back() const { return arr_[size_ - 1]; }

bool String::Empty() const { return size_ == 0; }

size_t String::Size() const { return size_; }

size_t String::Capacity() const { return capacity_; }

char* String::Data() { return arr_; }

const char* String::Data() const { return arr_; }

int SpaceShip(const String& first, const String& second) {
    int res = 0;
    size_t len = first.Size();
    if (second.Size() < len) {
        len = second.Size();
    }

    for (size_t i = 0; i < len; i++) {
        if (first[i] > second[i]) {
            return 1;
        }
        if (first[i] < second[i]) {
            return -1;
        }
    }
    if (first.Size() > second.Size()) {
        return 1;
    }
    if (first.Size() < second.Size()) {
        return -1;
    }
    return 0;
}

bool String::operator==(const String& other) const {
    return SpaceShip(*this, other) == 0;
}
bool String::operator!=(const String& other) const {
    return SpaceShip(*this, other) != 0;
}
bool String::operator>(const String& other) const {
    return SpaceShip(*this, other) == 1;
}
bool String::operator<(const String& other) const {
    return SpaceShip(*this, other) == -1;
}
bool String::operator>=(const String& other) const {
    return SpaceShip(*this, other) != -1;
}
bool String::operator<=(const String& other) const {
    return SpaceShip(*this, other) != 1;
}

String String::operator+(const String& other) const {
    String tmp = String(size_ + other.size_, '\0');
    for (size_t i = 0; i < size_; i++) {
        tmp[i] = arr_[i];
    }
    for (size_t i = 0; i < other.size_; i++) {
        tmp[size_ + i] = other.arr_[i];
    }
    return tmp;
}

String& String::operator+=(const String& other) {
    Reserve(size_ + other.size_);
    for (size_t i = 0; i < other.size_; i++) {
        arr_[size_ + i] = other.arr_[i];
    }
    size_ += other.size_;
    return *this;
}

String String::operator*(int num) const {
    String tmp = String(size_ * num, '\0');
    for (size_t i = 0; i < size_ * num; i++) {
        tmp[i] = arr_[i % size_];
    }
    return tmp;
}

String& String::operator*=(int num) {
    Reserve(size_ * num);
    for (size_t i = size_; i < capacity_; i++) {
        arr_[i] = arr_[i % size_];
    }
    size_ = capacity_;
    return *this;
}

std::vector<String> String::Split(const String& delim) {
    std::vector<String> parts = std::vector<String>();
    String tmp = String();
    for (size_t i = 0; i < size_; i++) {
        if (arr_[i] == delim[0]) {
            bool flag = true;
            size_t counter;
            for (counter = 1; counter < delim.size_; counter++) {
                if (i + counter >= size_ || arr_[i + counter] != delim[counter]) {
                    flag = false;
                    break;
                }
            }
            if (flag) {
                tmp.ShrinkToFit();
                parts.push_back(tmp);
                tmp = String();
                i = i + counter - 1;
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

String String::Join(const std::vector<String>& strs) const {
    if (strs.size() == 0) {
        return String("");
    }
    String str;
    size_t all_size = (strs.size() - 1) * size_;
    for (size_t i = 0; i < strs.size(); i++) {
        all_size += strs[i].size_;
    }
    str = String(all_size, '\0');
    str.Clear();
    str += strs[0];
    for (size_t i = 1; i < strs.size(); i++) {
        str += *this;
        str += strs[i];
    }
    return str;
}

std::ostream& operator<<(std::ostream& cout, const String& str) {
    for (size_t i = 0; i < str.Size(); i++) {
        cout << str[i];
    }
    return cout;
}

std::istream& operator>>(std::istream& cin, String& str) {
    str.Clear();
    char elem;
    while (str.Size() == 0) {
        while (cin.read(&elem, 1) && elem != ' ' && elem != '\n') {
            str.PushBack(elem);
        }
    }
    return cin;
}

int main()
{
    std::cout << (String(" ") == String("").Join({ " " }));
    char a;
    std::cin >> a;
}

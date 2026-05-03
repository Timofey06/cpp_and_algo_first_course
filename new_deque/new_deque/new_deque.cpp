#pragma once
#include <cstddef>
#include <iostream>
#include <vector>

template <typename T>
class Deque {
public:
    template <bool IsConst>
    class Iterator;
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    Deque() = default;
    Deque(const Deque<T>& other);
    Deque(size_t count) : Deque(count, T()) {}
    Deque(size_t count, const T& value);
    ~Deque();
    Deque& operator=(const Deque<T>& other);

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    const T& operator[](size_t index) const { return elem_by_index(index); }
    T& operator[](size_t index) { return elem_by_index(index); }
    const T& at(size_t index) const;
    T& at(size_t index);

    void push_back(const T& value);
    void pop_back();
    void push_front(const T& value);
    void pop_front();

    iterator begin();
    const_iterator begin() const { return cbegin(); }
    const_iterator cbegin() const;

    iterator end();
    const_iterator end() const { return cend(); }
    const_iterator cend() const;

    reverse_iterator rbegin() { return std::make_reverse_iterator(end()); }
    const_reverse_iterator rbegin() const;
    const_reverse_iterator crbegin() const;

    reverse_iterator rend() { return std::make_reverse_iterator(begin()); }
    const_reverse_iterator rend() const;
    const_reverse_iterator crend() const;

    void insert(iterator iter, const T& value);
    void erase(iterator iter);

private:
    class Bucket;

    T& elem_by_index(size_t index) const;
    void reserve(bool front);
    void add_bucket(int64_t index);
    Bucket** create_base_data();

    static const int64_t kBucketSize = 5;
    size_t size_ = 0;
    size_t capasity_ = 2 * kBucketSize;
    int64_t shift_ = kBucketSize;
    Bucket** data_ = create_base_data();
};

#pragma region Deque
template <typename T>
Deque<T>::const_reverse_iterator Deque<T>::rbegin() const {
    return std::make_reverse_iterator(cend());
}

template <typename T>
Deque<T>::const_reverse_iterator Deque<T>::crbegin() const {
    return std::make_reverse_iterator(cend());
}

template <typename T>
Deque<T>::const_reverse_iterator Deque<T>::rend() const {
    return std::make_reverse_iterator(cbegin());
}

template <typename T>
Deque<T>::const_reverse_iterator Deque<T>::crend() const {
    return std::make_reverse_iterator(cbegin());
}

template <typename T>
Deque<T>::Deque(const Deque<T>& other)
    : size_(other.size_),
    capasity_(other.capasity_),
    shift_(other.shift_),
    data_(nullptr) {
    data_ = new Bucket * [capasity_ / kBucketSize];
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        data_[i] = new Bucket();
        data_[i]->constract();
    }
    for (size_t i = 0; i < size_; ++i) {
        new (&elem_by_index(i)) T(other[i]);
    }
}

template <typename T>
Deque<T>::Deque(size_t count, const T& value)
    : size_(count),
    capasity_(((count - 1) / kBucketSize + 2)* kBucketSize),
    shift_(0),
    data_(nullptr) {
    data_ = new Bucket * [capasity_ / kBucketSize];
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        data_[i] = new Bucket();
        data_[i]->constract();
    }
    for (size_t i = 0; i < size_; ++i) {
        try {
            new (&elem_by_index(i)) T(value);
        }
        catch (...) {
            for (size_t j = 0; j < i; ++j) {
                (elem_by_index(j)).~T();
            }
            for (size_t j = 0; j < capasity_ / kBucketSize; ++j) {
                delete data_[j];
            }
            delete[] data_;
            throw;
        }
    }
}

template <typename T>
Deque<T>::~Deque() {
    for (size_t i = 0; i < size_; ++i) {
        (elem_by_index(i)).~T();
    }
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        delete data_[i];
    }
    delete[] data_;
}

template <typename T>
Deque<T>& Deque<T>::operator=(const Deque<T>& other) {
    Deque copy(other);
    std::swap(size_, copy.size_);
    std::swap(capasity_, copy.capasity_);
    std::swap(shift_, copy.shift_);
    std::swap(data_, copy.data_);
    return *this;
}

template <typename T>
T& Deque<T>::elem_by_index(size_t index) const {
    size_t current_bucket = (index + shift_) / kBucketSize;
    size_t current_index = (index + shift_) % kBucketSize;
    return (*data_[current_bucket])[current_index];
}

template <typename T>
void Deque<T>::reserve(bool front) {
    size_t new_cap = capasity_ * 2;
    Bucket** new_data = new Bucket * [new_cap / kBucketSize];
    size_t arr_shift = 0;
    if (front) {
        shift_ += capasity_;
        arr_shift = capasity_ / kBucketSize;
    }
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        new_data[i + arr_shift] = data_[i];
        data_[i] = nullptr;
    }
    for (size_t i = capasity_ / kBucketSize; i < new_cap / kBucketSize; ++i) {
        new_data[i - arr_shift] = new Bucket();
    }
    delete[] data_;
    data_ = new_data;
    capasity_ = new_cap;
}

template <typename T>
void Deque<T>::add_bucket(int64_t index) {
    if (index < 0) {
        index += capasity_ / kBucketSize;
        reserve(true);
    }
    if (index > static_cast<int64_t>(capasity_ / kBucketSize - 1)) {
        reserve(false);
    }
}

template <typename T>
typename Deque<T>::Bucket** Deque<T>::create_base_data() {
    Bucket** base_data = new Bucket*[2];
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        base_data[i] = new Bucket();
        base_data[i]->constract();
    }
    return base_data;
}

template <typename T>
void Deque<T>::erase(Deque<T>::iterator iter) {
    iterator pointer = iter;
    ++pointer;
    while (pointer < end()) {
        std::swap(*iter, *pointer);
        ++iter;
        ++pointer;
    }
    pop_back();
}

template <typename T>
void Deque<T>::insert(Deque<T>::iterator iter, const T& value) {
    push_back(value);
    iterator pointer = end() - 1;
    iterator pointer2 = end() - 2;
    while (pointer2 > iter) {
        std::swap(*pointer, *pointer2);
        --pointer;
        --pointer2;
    }
}

template <typename T>
void Deque<T>::push_back(const T& value) {
    size_t current_bucket = (size_ + shift_) / kBucketSize;
    size_t index = (size_ + shift_) % kBucketSize;
    if (index == kBucketSize - 1) {
        add_bucket(current_bucket + 1);
    }
    (data_[current_bucket])->insert(value, index);
    ++size_;
}

template <typename T>
void Deque<T>::pop_back() {
    size_t current_bucket = (size_ + shift_) / kBucketSize;
    size_t index = (shift_ + size_) % kBucketSize;
    (data_[current_bucket])->erase(index);
    --size_;
}

template <typename T>
void Deque<T>::push_front(const T& value) {
    int64_t current_bucket = ((shift_ - 1) / kBucketSize);
    int64_t index = (shift_ - 1) % kBucketSize;
    if (index == -1) {
        add_bucket(current_bucket - 1);
        index += kBucketSize;
        current_bucket = (capasity_ / kBucketSize) / 2 - 1;
    }
    (data_[current_bucket])->insert(value, index);
    --shift_;
    ++size_;
}

template <typename T>
void Deque<T>::pop_front() {
    size_t current_bucket = (shift_ / kBucketSize);
    size_t index = shift_ % kBucketSize;
    (data_[current_bucket])->erase(index);
    ++shift_;
    --size_;
}

template <typename T>
const T& Deque<T>::at(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Error");
    }
    return elem_by_index(index);
}

template <typename T>
T& Deque<T>::at(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Error");
    }
    return elem_by_index(index);
}

template <typename T>
Deque<T>::iterator Deque<T>::begin() {
    Bucket** pointer = data_ + (shift_ / kBucketSize);
    size_t in_bucket_index = shift_ % kBucketSize;
    return iterator(pointer, in_bucket_index);
}

template <typename T>
Deque<T>::iterator Deque<T>::end() {
    Bucket** pointer = data_ + ((shift_ + size_) / kBucketSize);
    size_t in_bucket_index = (shift_ + size_) % kBucketSize;
    return iterator(pointer, in_bucket_index);
}

template <typename T>
Deque<T>::const_iterator Deque<T>::cbegin() const {
    Bucket** pointer = data_ + (shift_ / kBucketSize);
    size_t in_bucket_index = shift_ % kBucketSize;
    return const_iterator(pointer, in_bucket_index);
}

template <typename T>
Deque<T>::const_iterator Deque<T>::cend() const {
    Bucket** pointer = data_ + ((shift_ + size_) / kBucketSize);
    size_t in_bucket_index = (shift_ + size_) % kBucketSize;
    return const_iterator(pointer, in_bucket_index);
}
#pragma endregion

template <typename T>
class Deque<T>::Bucket {
public:
    Bucket() = default;
    ~Bucket() { delete[] reinterpret_cast<std::byte*>(data_); }

    void constract();
    T& operator[](size_t index) { return data_[index]; }
    bool empty() const { return data_ == nullptr; }

    void insert(const T& value, size_t index);
    void erase(size_t index) { data_[index].~T(); };

private:
    T* data_ = nullptr;
};

#pragma region Bucket
template <typename T>
void Deque<T>::Bucket::constract() {
    data_ = reinterpret_cast<T*>(new std::byte[kBucketSize * sizeof(T)]);
}

template <typename T>
void Deque<T>::Bucket::insert(const T& value, size_t index) {
    if (empty()) {
        constract();
    }
    new (data_ + index) T(value);
}
#pragma endregion

template <typename T>
template <bool IsConst>
class Deque<T>::Iterator {
public:
    using value_type = std::conditional_t<IsConst, const T, T>;
    using pointer = value_type*;
    using bucket_pointer = Bucket**;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::random_access_iterator_tag;
    using iterator_concept = std::random_access_iterator_tag;

    Iterator(bucket_pointer bucket, size_t index)
        : pointer_(bucket),
        in_bucket_index_(index),
        elem_pointer_(&((*(*bucket))[index])) {}

    Iterator& operator++() { return (*this += 1); }
    Iterator& operator--() { return (*this -= 1); }
    Iterator operator++(int);
    Iterator operator--(int);

    Iterator& operator+=(difference_type value);
    Iterator& operator-=(difference_type value);
    Iterator operator+(difference_type value) const;
    Iterator operator-(difference_type value) const;

    difference_type operator-(const Iterator& other) const;

    reference operator*() const { return *elem_pointer_; }
    pointer operator->() const;

    bool operator==(const Iterator& other) const;
    bool operator!=(const Iterator& other) const { return !operator==(other); }
    bool operator<(const Iterator& other) const;
    bool operator<=(const Iterator& other) const { return !operator>(other); }
    bool operator>=(const Iterator& other) const { return !(operator<(other)); }
    bool operator>(const Iterator& other) const { return other < *this; }

private:
    bucket_pointer pointer_;
    pointer elem_pointer_;
    difference_type in_bucket_index_;
};

#pragma region Iterator
template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst> Deque<T>::Iterator<IsConst>::operator++(int) {
    Iterator copy = *this;
    operator++();
    return copy;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst> Deque<T>::Iterator<IsConst>::operator--(int) {
    Iterator copy = *this;
    operator--();
    return copy;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst>& Deque<T>::Iterator<IsConst>::operator+=(
    difference_type value) {
    if (value < 0) {
        return this->operator-=(-value);
    }
    in_bucket_index_ += value;
    difference_type bucket_step = in_bucket_index_ / kBucketSize;
    in_bucket_index_ %= kBucketSize;
    pointer_ += bucket_step;
    elem_pointer_ = &((*(*pointer_))[in_bucket_index_]);
    return *this;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst>& Deque<T>::Iterator<IsConst>::operator-=(
    difference_type value) {
    if (value < 0) {
        return this->operator+=(-value);
    }
    in_bucket_index_ -= value;
    difference_type bucket_step = in_bucket_index_ / kBucketSize;
    in_bucket_index_ %= kBucketSize;
    if (in_bucket_index_ < 0) {
        in_bucket_index_ += kBucketSize;
        bucket_step -= 1;
    }
    pointer_ += bucket_step;
    elem_pointer_ = &((*(*pointer_))[in_bucket_index_]);
    return *this;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst> Deque<T>::Iterator<IsConst>::operator+(
    difference_type value) const {
    Iterator copy = *this;
    copy += value;
    return copy;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst> Deque<T>::Iterator<IsConst>::operator-(
    difference_type value) const {
    Iterator copy = *this;
    copy -= value;
    return copy;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst>::difference_type
Deque<T>::Iterator<IsConst>::operator-(const Iterator& other) const {
    difference_type buck_count = pointer_ - other.pointer_;
    buck_count *= kBucketSize;
    buck_count += in_bucket_index_ - other.in_bucket_index_;
    return buck_count;
}

template <typename T>
template <bool IsConst>
Deque<T>::Iterator<IsConst>::pointer Deque<T>::Iterator<IsConst>::operator->()
const {
    return elem_pointer_;
}

template <typename T>
template <bool IsConst>
bool Deque<T>::Iterator<IsConst>::operator==(const Iterator& other) const {
    return (elem_pointer_ == other.elem_pointer_);
}

template <typename T>
template <bool IsConst>
bool Deque<T>::Iterator<IsConst>::operator<(const Iterator& other) const {
    return (pointer_ < other.pointer_) ||
        (pointer_ == other.pointer_ &&
            in_bucket_index_ < other.in_bucket_index_);
}
#pragma endregion

struct NotDefaultConstructible {
    NotDefaultConstructible() = delete;
    NotDefaultConstructible(int data) : data(data) {}
    int data;

    auto operator<=>(const NotDefaultConstructible&) const = default;
};

int main() {
    Deque<NotDefaultConstructible> d(1000, { 1 });
    auto start_size = d.size();

    d.insert(d.begin() + static_cast<int>(start_size) / 2,
        NotDefaultConstructible{ 2 });
    std::cout << (d.size() == start_size + 1);
    d.erase(d.begin() + static_cast<int>(start_size) / 2 - 1);
    std::cout << (d.size() == start_size);

    std::cout << (size_t(std::count(d.begin(), d.end(), NotDefaultConstructible{ 1 }))
        == start_size - 1);
    std::cout << (std::count(d.begin(), d.end(), NotDefaultConstructible{ 2 }) == 1);

    Deque<NotDefaultConstructible> copy;
    for (const auto& item : d) {
        copy.insert(copy.end(), item);
    }

    std::cout << (d.size() == copy.size());
    std::cout << (std::equal(d.begin(), d.end(), copy.begin()));
}

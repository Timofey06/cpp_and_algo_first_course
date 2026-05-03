#pragma once
#include <cstddef>
#include <iostream>
#include <vector>

template <typename T, typename Allocator = std::allocator<T>>
class Deque {
private:
    template <bool IsConst>
    class Iterator;

public:
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using allocator_type = Allocator;

    Deque() = default;
    Deque(const Allocator& alloc) : alloc_(alloc) {}
    Deque(const Deque<T, Allocator>& other);
    explicit Deque(size_t count, const Allocator& alloc = Allocator());
    Deque(size_t count, const T& value, const Allocator& alloc = Allocator());
    Deque(Deque&& other);
    Deque(std::initializer_list<T> init, const Allocator& alloc = Allocator());
    ~Deque();
    Deque& operator=(const Deque<T, Allocator>& other);
    Deque& operator=(Deque<T, Allocator>&& other);

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    Allocator get_allocator() const { return alloc_; }

    const T& operator[](size_t index) const { return elem_by_index(index); }
    T& operator[](size_t index) { return elem_by_index(index); }
    const T& at(size_t index) const;
    T& at(size_t index);

    void push_back(const T& value);
    void push_back(T&& value);
    template <typename... Args>
    void emplace_back(Args&&... value);
    void pop_back();
    void push_front(const T& value);
    void push_front(T&& value);
    template <typename... Args>
    void emplace_front(Args&&... value);
    void pop_front();

    iterator begin();
    const_iterator begin() const { return cbegin(); }
    const_iterator cbegin() const;

    iterator end();
    const_iterator end() const { return cend(); }
    const_iterator cend() const;

    reverse_iterator rbegin();
    const_reverse_iterator rbegin() const;
    const_reverse_iterator crbegin() const;

    reverse_iterator rend();
    const_reverse_iterator rend() const;
    const_reverse_iterator crend() const;

    void insert(iterator iter, const T& value);
    void insert(iterator iter, T&& value);
    template <typename... Args>
    void emplace(iterator iter, Args&&... value);
    void erase(iterator iter);

private:
    class Bucket;
    using alloc_traits = std::allocator_traits<Allocator>;
    using bucket_alloc = typename alloc_traits::template rebind_alloc<Bucket>;
    using bucket_alloc_traits =
        typename alloc_traits::template rebind_traits<Bucket>;
    using bucket_star_alloc =
        typename alloc_traits::template rebind_alloc<Bucket*>;
    using bucket_star_alloc_traits =
        typename alloc_traits::template rebind_traits<Bucket*>;

    T& elem_by_index(size_t index) const;
    void reserve(bool front);
    void add_bucket(int64_t index);
    void create_base_data();
    void clear();
    void constructor_error(size_t ind);

    static const int64_t kBucketSize = 5;
    size_t size_ = 0;
    size_t capasity_ = 0;
    int64_t shift_ = 0;
    Bucket** data_ = nullptr;
    [[no_unique_address]] Allocator alloc_;
};

#pragma region Deque
template <typename T, typename Alloc>
Deque<T, Alloc>::reverse_iterator Deque<T, Alloc>::rbegin() {
    if (data_ == nullptr) {
        return reverse_iterator();
    }
    return std::make_reverse_iterator(end());
}

template <typename T, typename Alloc>
Deque<T, Alloc>::const_reverse_iterator Deque<T, Alloc>::rbegin() const {
    return crbegin();
}

template <typename T, typename Alloc>
Deque<T, Alloc>::const_reverse_iterator Deque<T, Alloc>::crbegin() const {
    if (data_ == nullptr) {
        return const_reverse_iterator();
    }
    return std::make_reverse_iterator(cend());
}

template <typename T, typename Alloc>
Deque<T, Alloc>::reverse_iterator Deque<T, Alloc>::rend() {
    if (data_ == nullptr) {
        return reverse_iterator();
    }
    return std::make_reverse_iterator(begin());
}

template <typename T, typename Alloc>
Deque<T, Alloc>::const_reverse_iterator Deque<T, Alloc>::rend() const {
    return crend();
}

template <typename T, typename Alloc>
Deque<T, Alloc>::const_reverse_iterator Deque<T, Alloc>::crend() const {
    if (data_ == nullptr) {
        return const_reverse_iterator();
    }
    return std::make_reverse_iterator(cbegin());
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::constructor_error(size_t ind) {
    for (size_t j = 0; j < ind; ++j) {
        pop_front();
    }
    bucket_star_alloc b_s_alloc(alloc_);
    bucket_alloc b_alloc(alloc_);
    for (size_t j = 0; j < capasity_ / kBucketSize; ++j) {
        bucket_alloc_traits::destroy(b_alloc, data_[j]);
        bucket_alloc_traits::deallocate(b_alloc, data_[j], 1);
    }
    bucket_star_alloc_traits::deallocate(b_s_alloc, data_,
        capasity_ / kBucketSize);
}

template <typename T, typename Alloc>
Deque<T, Alloc>::Deque(const Deque<T, Alloc>& other)
    : alloc_(
        alloc_traits::select_on_container_copy_construction(other.alloc_)) {
    create_base_data();
    for (size_t i = 0; i < other.size(); ++i) {
        try {
            emplace_back(other[i]);
        }
        catch (...) {
            constructor_error(i);
            throw;
        }
    }
}

template <typename T, typename Alloc>
Deque<T, Alloc>::Deque(size_t count, const Alloc& alloc) : alloc_(alloc) {
    create_base_data();
    for (size_t i = 0; i < count; ++i) {
        try {
            emplace_back();
        }
        catch (...) {
            constructor_error(i);
            throw;
        }
    }
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(size_t count, const T& value, const Allocator& alloc)
    : alloc_(alloc) {
    create_base_data();
    for (size_t i = 0; i < count; ++i) {
        try {
            emplace_back(value);
        }
        catch (...) {
            constructor_error(i);
            throw;
        }
    }
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(Deque<T, Allocator>&& other) {
    *this = std::move(other);
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(std::initializer_list<T> init,
    const Allocator& alloc)
    : alloc_(alloc) {
    create_base_data();
    for (size_t i = 0; i < init.size(); ++i) {
        try {
            emplace_back(*(init.begin() + i));
        }
        catch (...) {
            constructor_error(i);
            throw;
        }
    }
}

template <typename T, typename Alloc>
Deque<T, Alloc>::~Deque() {
    clear();
}

template <typename T, typename Alloc>
Deque<T, Alloc>& Deque<T, Alloc>::operator=(const Deque<T, Alloc>& other) {
    Deque copy(other);
    std::swap(size_, copy.size_);
    std::swap(capasity_, copy.capasity_);
    std::swap(shift_, copy.shift_);
    std::swap(data_, copy.data_);
    if constexpr (alloc_traits::propagate_on_container_copy_assignment::value) {
        alloc_ = other.alloc_;
    }
    return *this;
}

template <typename T, typename Alloc>
Deque<T, Alloc>& Deque<T, Alloc>::operator=(Deque<T, Alloc>&& other) {
    clear();
    if constexpr (alloc_traits::propagate_on_container_move_assignment::value) {
        size_ = std::move(other.size_);
        capasity_ = std::move(other.capasity_);
        shift_ = std::move(other.shift_);
        alloc_ = std::move(other.alloc_);
        data_ = std::move(other.data_);
    }
    else {
        create_base_data();
        for (size_t i = 0; i < other.size_; ++i) {
            emplace_back(std::move(other[i]));
        }
        other.clear();
    }
    other.create_base_data();
    return *this;
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::clear() {
    for (size_t i = 0; i < size_; ++i) {
        alloc_traits::destroy(alloc_, &elem_by_index(i));
    }
    bucket_alloc b_alloc(alloc_);
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        bucket_alloc_traits::destroy(b_alloc, data_[i]);
        bucket_alloc_traits::deallocate(b_alloc, data_[i], 1);
    }
    bucket_star_alloc b_s_alloc(alloc_);
    bucket_star_alloc_traits::deallocate(b_s_alloc, data_,
        capasity_ / kBucketSize);
}

template <typename T, typename Alloc>
T& Deque<T, Alloc>::elem_by_index(size_t index) const {
    size_t current_bucket = (index + shift_) / kBucketSize;
    size_t current_index = (index + shift_) % kBucketSize;
    return (*data_[current_bucket])[current_index];
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::reserve(bool front) {
    size_t new_cap = capasity_ * 2;
    bucket_star_alloc b_s_alloc(alloc_);
    bucket_alloc b_alloc(alloc_);
    Bucket** new_data =
        bucket_star_alloc_traits::allocate(b_s_alloc, new_cap / kBucketSize);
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
        new_data[i - arr_shift] = bucket_alloc_traits::allocate(b_alloc, 1);
        bucket_alloc_traits::construct(b_alloc, new_data[i - arr_shift], alloc_);
    }
    bucket_star_alloc_traits::deallocate(b_s_alloc, data_,
        capasity_ / kBucketSize);
    data_ = new_data;
    capasity_ = new_cap;
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::add_bucket(int64_t index) {
    if (index < 0) {
        index += capasity_ / kBucketSize;
        reserve(true);
    }
    if (index > static_cast<int64_t>(capasity_ / kBucketSize - 1)) {
        reserve(false);
    }
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::create_base_data() {
    capasity_ = kBucketSize * 2;
    shift_ = kBucketSize;
    size_ = 0;
    bucket_star_alloc b_s_alloc(alloc_);
    bucket_alloc b_alloc(alloc_);
    data_ = bucket_star_alloc_traits::allocate(b_s_alloc, 2);
    for (size_t i = 0; i < capasity_ / kBucketSize; ++i) {
        data_[i] = bucket_alloc_traits::allocate(b_alloc, 1);
        bucket_alloc_traits::construct(b_alloc, data_[i], alloc_);
        data_[i]->construct();
    }
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::erase(Deque<T, Alloc>::iterator iter) {
    iterator pointer = iter;
    ++pointer;
    while (pointer < end()) {
        std::swap(*iter, *pointer);
        ++iter;
        ++pointer;
    }
    pop_back();
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::insert(Deque<T, Alloc>::iterator iter, const T& value) {
    emplace(iter, value);
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::insert(Deque<T, Alloc>::iterator iter, T&& value) {
    emplace(iter, std::move(value));
}

template <typename T, typename Alloc>
template <typename... Args>
void Deque<T, Alloc>::emplace(Deque<T, Alloc>::iterator iter, Args&&... value) {
    if (iter == end()) {
        emplace_back(std::forward<Args>(value)...);
        return;
    }
    emplace_back(std::forward<Args>(value)...);
    iterator pointer = end() - 1;
    iterator pointer2 = end() - 2;
    while (pointer2 > iter) {
        std::swap(*pointer, *pointer2);
        --pointer;
        --pointer2;
    }
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::push_back(const T& value) {
    emplace_back(value);
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::push_back(T&& value) {
    emplace_back(std::move(value));
}

template <typename T, typename Alloc>
template <typename... Args>
void Deque<T, Alloc>::emplace_back(Args&&... value) {
    if (data_ == nullptr) {
        create_base_data();
    }
    size_t current_bucket = (size_ + shift_) / kBucketSize;
    size_t index = (size_ + shift_) % kBucketSize;
    if (index == kBucketSize - 1) {
        add_bucket(current_bucket + 1);
    }
    (data_[current_bucket])->emplace(index, std::forward<Args>(value)...);
    ++size_;
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::pop_back() {
    size_t current_bucket = (size_ + shift_) / kBucketSize;
    size_t index = (shift_ + size_) % kBucketSize;
    (data_[current_bucket])->erase(index);
    --size_;
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::push_front(const T& value) {
    emplace_front(value);
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::push_front(T&& value) {
    emplace_front(std::move(value));
}

template <typename T, typename Alloc>
template <typename... Args>
void Deque<T, Alloc>::emplace_front(Args&&... value) {
    if (data_ == nullptr) {
        create_base_data();
    }
    int64_t current_bucket = ((shift_ - 1) / kBucketSize);
    int64_t index = (shift_ - 1) % kBucketSize;
    if (index == -1) {
        add_bucket(current_bucket - 1);
        index += kBucketSize;
        current_bucket = (capasity_ / kBucketSize) / 2 - 1;
    }
    (data_[current_bucket])->emplace(index, std::forward<Args>(value)...);
    --shift_;
    ++size_;
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::pop_front() {
    size_t current_bucket = (shift_ / kBucketSize);
    size_t index = shift_ % kBucketSize;
    (data_[current_bucket])->erase(index);
    ++shift_;
    --size_;
}

template <typename T, typename Alloc>
const T& Deque<T, Alloc>::at(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Error");
    }
    return elem_by_index(index);
}

template <typename T, typename Alloc>
T& Deque<T, Alloc>::at(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Error");
    }
    return elem_by_index(index);
}

template <typename T, typename Alloc>
Deque<T, Alloc>::iterator Deque<T, Alloc>::begin() {
    if (data_ == nullptr) {
        return iterator();
    }
    Bucket** pointer = data_ + (shift_ / kBucketSize);
    size_t in_bucket_index = shift_ % kBucketSize;
    return iterator(pointer, in_bucket_index);
}

template <typename T, typename Alloc>
Deque<T, Alloc>::iterator Deque<T, Alloc>::end() {
    if (data_ == nullptr) {
        return iterator();
    }
    Bucket** pointer = data_ + ((shift_ + size_) / kBucketSize);
    size_t in_bucket_index = (shift_ + size_) % kBucketSize;
    return iterator(pointer, in_bucket_index);
}

template <typename T, typename Alloc>
Deque<T, Alloc>::const_iterator Deque<T, Alloc>::cbegin() const {
    if (data_ == nullptr) {
        return const_iterator();
    }
    Bucket** pointer = data_ + (shift_ / kBucketSize);
    size_t in_bucket_index = shift_ % kBucketSize;
    return const_iterator(pointer, in_bucket_index);
}

template <typename T, typename Alloc>
Deque<T, Alloc>::const_iterator Deque<T, Alloc>::cend() const {
    if (data_ == nullptr) {
        return const_iterator();
    }
    Bucket** pointer = data_ + ((shift_ + size_) / kBucketSize);
    size_t in_bucket_index = (shift_ + size_) % kBucketSize;
    return const_iterator(pointer, in_bucket_index);
}
#pragma endregion

template <typename T, typename Alloc>
class Deque<T, Alloc>::Bucket {
public:
    Bucket(const Alloc& alloc) : alloc_(alloc) {}
    ~Bucket();

    void construct();
    T& operator[](size_t index) { return data_[index]; }
    bool empty() const { return data_ == nullptr; }

    void insert(const T& value, size_t index);
    void insert(T&& value, size_t index);
    template <typename... Args>
    void emplace(size_t index, Args&&... value);
    void erase(size_t index) { alloc_traits::destroy(alloc_, data_ + index); };

private:
    using alloc_traits = std::allocator_traits<Alloc>;

    T* data_ = nullptr;
    Alloc alloc_;
};

#pragma region Bucket
template <typename T, typename Alloc>
Deque<T, Alloc>::Bucket::~Bucket() {
    if (data_ != nullptr) {
        alloc_traits::deallocate(alloc_, data_, kBucketSize);
    }
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::Bucket::construct() {
    data_ = alloc_traits::allocate(alloc_, kBucketSize);
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::Bucket::insert(const T& value, size_t index) {
    if (empty()) {
        construct();
    }
    alloc_traits::construct(alloc_, data_ + index, value);
}

template <typename T, typename Alloc>
void Deque<T, Alloc>::Bucket::insert(T&& value, size_t index) {
    if (empty()) {
        construct();
    }
    alloc_traits::construct(alloc_, data_ + index, std::move(value));
}

template <typename T, typename Alloc>
template <typename... Args>
void Deque<T, Alloc>::Bucket::emplace(size_t index, Args&&... value) {
    if (empty()) {
        construct();
    }
    alloc_traits::construct(alloc_, data_ + index, std::forward<Args>(value)...);
}
#pragma endregion

template <typename T, typename Alloc>
template <bool IsConst>
class Deque<T, Alloc>::Iterator {
public:
    using value_type = std::conditional_t<IsConst, const T, T>;
    using pointer = value_type*;
    using bucket_pointer = Bucket**;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::random_access_iterator_tag;
    using iterator_concept = std::random_access_iterator_tag;

    Iterator() = default;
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
    bucket_pointer pointer_ = nullptr;
    pointer elem_pointer_ = nullptr;
    difference_type in_bucket_index_ = 0;
};

#pragma region Iterator
template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>
Deque<T, Alloc>::Iterator<IsConst>::operator++(int) {
    Iterator copy = *this;
    operator++();
    return copy;
}

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>
Deque<T, Alloc>::Iterator<IsConst>::operator--(int) {
    Iterator copy = *this;
    operator--();
    return copy;
}

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>&
Deque<T, Alloc>::Iterator<IsConst>::operator+=(difference_type value) {
    if (value == 0) {
        return *this;
    }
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

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>&
Deque<T, Alloc>::Iterator<IsConst>::operator-=(difference_type value) {
    if (value == 0) {
        return *this;
    }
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

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>
Deque<T, Alloc>::Iterator<IsConst>::operator+(difference_type value) const {
    Iterator copy = *this;
    copy += value;
    return copy;
}

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>
Deque<T, Alloc>::Iterator<IsConst>::operator-(difference_type value) const {
    Iterator copy = *this;
    copy -= value;
    return copy;
}

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>::difference_type
Deque<T, Alloc>::Iterator<IsConst>::operator-(const Iterator& other) const {
    difference_type buck_count = pointer_ - other.pointer_;
    buck_count *= kBucketSize;
    buck_count += in_bucket_index_ - other.in_bucket_index_;
    return buck_count;
}

template <typename T, typename Alloc>
template <bool IsConst>
Deque<T, Alloc>::Iterator<IsConst>::pointer
Deque<T, Alloc>::Iterator<IsConst>::operator->() const {
    return elem_pointer_;
}

template <typename T, typename Alloc>
template <bool IsConst>
bool Deque<T, Alloc>::Iterator<IsConst>::operator==(
    const Iterator& other) const {
    return (elem_pointer_ == other.elem_pointer_);
}

template <typename T, typename Alloc>
template <bool IsConst>
bool Deque<T, Alloc>::Iterator<IsConst>::operator<(
    const Iterator& other) const {
    return (pointer_ < other.pointer_) ||
        (pointer_ == other.pointer_ &&
            in_bucket_index_ < other.in_bucket_index_);
}
#pragma endregion


int main() {
    {
        Deque<int> empty;

        std::cout << (empty.end() - empty.begin() == 0);
        std::cout << (empty.begin() + 0 == empty.end());
        std::cout << (empty.end() - 0 == empty.begin());

        std::cout << (empty.rend() - empty.rbegin() == 0);
        std::cout << (empty.rbegin() + 0 == empty.rend());
        std::cout << (empty.rend() - 0 == empty.rbegin());

        std::cout << (empty.cend() - empty.cbegin() == 0);
        std::cout << (empty.cbegin() + 0 == empty.cend());
        std::cout << (empty.cend() - 0 == empty.cbegin());
    }

    {
        Deque<int> one(1);
        auto iter = one.end();

        std::cout << (--iter == one.begin());
        std::cout << (iter++ == one.begin());
    }

    {
        Deque<int> d(1000, 3);

        std::cout << (size_t(d.end() - d.begin()) == d.size());
        std::cout << (d.begin() + d.size() == d.end());
        std::cout << (d.end() - d.size() == d.begin());
    }

}
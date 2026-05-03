#include <iostream>

template <typename T, typename Allocator = std::allocator<T>>
class List {
public:
    template <bool IsConst>
    class Iterator;
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using value_type = T;
    using reference = T&;
    using allocator_type = Allocator;

#pragma region Constractors
    List() = default;
    List(size_t count, const T& value, const Allocator& alloc = Allocator())
        : size_(0), node_alloc_(alloc), main_node_() {
        try {
            for (size_t i = 0; i < count; i++) {
                push_back(value);
            }
        }
        catch (...) {
            while (size_ > 0) {
                pop_front();
            }
            throw;
        }
    }
    explicit List(size_t count, const Allocator& alloc = Allocator())
        : size_(0), node_alloc_(alloc), main_node_() {
        try {
            for (size_t i = 0; i < count; i++) {
                push_back();
            }
        }
        catch (...) {
            while (size_ > 0) {
                pop_front();
            }
            throw;
        }
    }
    List(const List& other)
        : size_(0),
        node_alloc_(node_alloc_traits::select_on_container_copy_construction(
            other.node_alloc_)),
        main_node_() {
        try {
            for (const T& iter : other) {
                push_back(iter);
            }
        }
        catch (...) {
            while (size_ > 0) {
                pop_front();
            }
            throw;
        }
    }
    List(std::initializer_list<T> init, const Allocator& alloc = Allocator())
        : size_(0), node_alloc_(alloc), main_node_() {
        try {
            for (const T& iter : init) {
                push_back(iter);
            }
        }
        catch (...) {
            while (size_ > 0) {
                pop_front();
            }
            throw;
        }
    }
    List& operator=(const List& other) {
        List copy(other);
        std::swap(size_, copy.size_);
        /*if (alloc_traits::propagate_on_container_copy_assignemnt::value) {
          node_alloc_ = other.node_alloc_;
        }*/
        if constexpr (alloc_traits::propagate_on_container_copy_assignment::value) {
            node_alloc_ = other.node_alloc_;
        }
    
        main_node_.left->right = &(copy.main_node_);
        main_node_.right->left = &(copy.main_node_);
        copy.main_node_.left->right = &(main_node_);
        copy.main_node_.right->left = &(main_node_);
        std::swap(main_node_, copy.main_node_);
        return *this;
    }
    ~List() {
        while (size_ > 0) {
            pop_front();
        }
    }
#pragma endregion

#pragma region Iterators
    iterator begin() { return iterator(main_node_.right); }
    const_iterator begin() const { return cbegin(); }
    const_iterator cbegin() const { return const_iterator(main_node_.right); }

    iterator end() { return iterator(fake_node()); }
    const_iterator end() const { return cend(); }
    const_iterator cend() const { return const_iterator(fake_node()); }

    iterator rbegin() { return reverse_iterator(main_node_.left); }
    const_iterator rbegin() const { return crbegin(); }
    const_iterator crbegin() const {
        return const_reverse_iterator(main_node_.left);
    }

    iterator rend() { return reverse_iterator(fake_node()); }
    const_iterator rend() const { return crend(); }
    const_iterator crend() const { return const_reverse_iterator(fake_node()); }
#pragma endregion

#pragma region Operations
    reference front() {
        return reinterpret_cast<Node*>(main_node_.right)->value();
    }
    const T& front() const {
        return reinterpret_cast<Node*>(main_node_.right)->value();
    }
    reference back() { return reinterpret_cast<Node*>(main_node_.left)->value(); }
    const T& back() const {
        return reinterpret_cast<Node*>(main_node_.left)->value();
    }

    bool empty() const { return &main_node_ == main_node_.left; }
    size_t size() const { return size_; }

    void push_back(const T& value) {
        FakeNode* new_node = create_node(value);
        FakeNode* pre_last = main_node_.left;
        new_node->left = pre_last;
        new_node->right = &main_node_;
        pre_last->right = new_node;
        main_node_.left = new_node;
        ++size_;
    }
    void push_back() {
        FakeNode* new_node = create_node();
        FakeNode* pre_last = main_node_.left;
        new_node->left = pre_last;
        new_node->right = &main_node_;
        pre_last->right = new_node;
        main_node_.left = new_node;
        ++size_;
    }
    void pop_back() {
        FakeNode* for_del = main_node_.left;
        FakeNode* pre_last = main_node_.left->left;
        pre_last->right = &main_node_;
        main_node_.left = pre_last;
        destroy_node(reinterpret_cast<Node*>(for_del));
        --size_;
    }

    void push_front(const T& value) {
        FakeNode* new_node = create_node(value);
        FakeNode* pre_first = main_node_.right;
        new_node->right = pre_first;
        new_node->left = &main_node_;
        pre_first->left = new_node;
        main_node_.right = new_node;
        ++size_;
    }
    void push_front() {
        FakeNode* new_node = create_node();
        FakeNode* pre_first = main_node_.right;
        new_node->right = pre_first;
        new_node->left = &main_node_;
        pre_first->left = new_node;
        main_node_.right = new_node;
        ++size_;
    }
    void pop_front() {
        FakeNode* for_del = main_node_.right;
        FakeNode* pre_first = main_node_.right->right;
        pre_first->left = &main_node_;
        main_node_.right = pre_first;
        destroy_node(reinterpret_cast<Node*>(for_del));
        --size_;
    }

    Allocator get_allocator() const { return node_alloc_; }
#pragma endregion

private:
    class FakeNode;
    class Node;

    using alloc_traits = std::allocator_traits<Allocator>;
    using node_alloc = typename alloc_traits::template rebind_alloc<Node>;
    using node_alloc_traits = typename alloc_traits::template rebind_traits<Node>;

    FakeNode* create_node(const T& value) {
        Node* ptr = node_alloc_traits::allocate(node_alloc_, 1);
        node_alloc_traits::construct(node_alloc_, ptr, value);
        return ptr;
    }
    FakeNode* create_node() {
        Node* ptr = node_alloc_traits::allocate(node_alloc_, 1);
        node_alloc_traits::construct(node_alloc_, ptr);
        return ptr;
    }
    void destroy_node(Node* ptr) {
        node_alloc_traits::destroy(node_alloc_, ptr);
        node_alloc_traits::deallocate(node_alloc_, ptr, 1);
    }
    FakeNode* fake_node() const { return main_node_.right->left; }

    size_t size_ = 0;
    node_alloc node_alloc_;
    FakeNode main_node_;
};

template <typename T, typename Allocator>
template <bool IsConst>
class List<T, Allocator>::Iterator {
public:
    using value_type = std::conditional_t<IsConst, const T, T>;
    using pointer = value_type*;
    using node_pointer = FakeNode*;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;
    using iterator_concept = std::bidirectional_iterator_tag;

    explicit Iterator(node_pointer point) : pointer_(point) {}

    Iterator& operator++() {
        pointer_ = pointer_->right;
        return *this;
    }
    Iterator operator++(int) {
        Iterator copy = *this;
        pointer_ = pointer_->right;
        return copy;
    }
    Iterator& operator--() {
        pointer_ = pointer_->left;
        return *this;
    }
    Iterator operator--(int) {
        Iterator copy = *this;
        pointer_ = pointer_->left;
        return copy;
    }

    reference operator*() const {
        return reinterpret_cast<Node*>(pointer_)->value();
    }
    pointer operator->() const {
        return &(reinterpret_cast<Node*>(pointer_)->value());
    }

    bool operator==(const Iterator& other) const {
        return pointer_ == other.pointer_;
    }
    bool operator!=(const Iterator& other) const {
        return pointer_ != other.pointer_;
    }

private:
    node_pointer pointer_;
};

template <typename T, typename Allocator>
class List<T, Allocator>::FakeNode {
public:
    FakeNode() = default;

    FakeNode* left = this;
    FakeNode* right = this;
};

template <typename T, typename Allocator>
class List<T, Allocator>::Node : public FakeNode {
public:
    Node() : FakeNode(), value_() {}
    Node(const T& value) : FakeNode(), value_(value) {}
    reference value() { return value_; }

private:
    value_type value_;
};


int main() {

    {
        List<int> l1 = { 1 };
        List<int> l2;
        l2 = l1;
    }
}
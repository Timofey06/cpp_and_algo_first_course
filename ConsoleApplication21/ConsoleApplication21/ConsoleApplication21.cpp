#include <iostream>

template <typename T>
class SplayTree {
public:
    void Insert(const T& key, const T& value) {
        InsertImpl(root_, key, value);
        ++size_;
    }

    std::pair<bool, T> Find(T key) { return FindImpl(root_, key); }

    size_t Size() {
        return size_;
    }

    SplayTree() : root_(nullptr), size_(0) {}

    ~SplayTree() { delete root_; }

private:
    template <typename T>
    class Node {
    public:
        void SetLeftChild(Node<T>* node) {
            left = node;
            if (node != nullptr) {
                node->parent = this;
            }
        }

        void SetRightChild(Node<T>* node) {
            right = node;
            if (node != nullptr) {
                node->parent = this;
            }
        }

        bool IsLeaf() {
            return (left == nullptr && right == nullptr);
        }

        bool IsThereRightChild() {
            return right != nullptr;
        }

        bool IsThereLeftChild() {
            return left != nullptr;
        }

        Node<T>(const T& key, const T& value)
            : key(key),
            value(value),
            left(nullptr),
            right(nullptr),
            parent(nullptr) {}

        ~Node<T>() {
            delete left;
            delete right;
        }

        T key;
        T value;

        Node<T>* left;
        Node<T>* right;
        Node<T>* parent;
    };

    void LeftRotate(Node<T>* node) {
        Node<T>* parent = node->parent;
        Node<T>* grand_parent = parent->parent;
        Node<T>* new_left = node->right;
        node->SetRightChild(parent);
        parent->SetLeftChild(new_left);

        if (grand_parent == nullptr) {
            root_ = node;
            node->parent = nullptr;
        }
        else if (grand_parent->left == parent) {
            grand_parent->SetLeftChild(node);
        }
        else {
            grand_parent->SetRightChild(node);
        }
    }

    void RightRotate(Node<T>* node) {
        Node<T>* parent = node->parent;
        Node<T>* grand_parent = parent->parent;
        Node<T>* new_right = node->left;
        node->SetLeftChild(parent);
        parent->SetRightChild(new_right);

        if (grand_parent == nullptr) {
            root_ = node;
            node->parent = nullptr;
        }
        else if (grand_parent->left == parent) {
            grand_parent->SetLeftChild(node);
        }
        else {
            grand_parent->SetRightChild(node);
        }
    }

    void Zig(Node<T>* node) {
        if (node->parent->left == node) {
            LeftRotate(node);
        }
        else {
            RightRotate(node);
        }
    }

    void ZigZig(Node<T>* node) {
        Zig(node->parent);
        Zig(node);
    }

    void ZigZag(Node<T>* node) {
        Zig(node);
        Zig(node);
    }

    void Splay(Node<T>* node) {
        while (node != root_) {
            if (node->parent == root_) {
                Zig(node);
            }
            else {
                bool direction_of_first_rotation = (node->parent->left == node);
                bool direction_of_second_rotation = (node->parent->parent->left == node->parent);

                if (direction_of_first_rotation == direction_of_second_rotation) {
                    ZigZig(node);
                }
                else {
                    ZigZag(node);
                }
            }
        }
    }

    void InsertImpl(Node<T>* node, const T& key, const T& value) {
        if (node == nullptr) {
            root_ = new Node<T>(key, value);
            return;
        }
        if (key > node->key) {
            if (!node->IsThereRightChild()) {
                node->SetRightChild(new Node<T>(key, value));
                Splay(node->right);
            }
            else {
                InsertImpl(node->right, key, value);
            }
        }
        else if (key < node->key) {
            if (!node->IsThereLeftChild()) {
                node->SetLeftChild(new Node<T>(key, value));
                Splay(node->left);
            }
            else {
                InsertImpl(node->left, key, value);
            }
        }
    }

    std::pair<bool, T> FindImpl(Node<T>* node, T key) {
        if (node == nullptr) {
            return std::pair<bool, T>(false, "");
        }
        if (node->key < key) {
            return FindImpl(node->right, key);
        }
        if (node->key > key) {
            return FindImpl(node->left, key);
        }
        Splay(node);
        return std::pair<bool, T>(true, node->value);
    }

    Node<T>* root_;
    size_t size_;
};

void InputData(SplayTree<std::string>& tree) {
    size_t count_of_name_pairs;
    std::cin >> count_of_name_pairs;
    for (size_t i = 0; i < count_of_name_pairs; ++i) {
        std::string name;
        std::string second_name;
        std::cin >> name >> second_name;
        tree.Insert(name, second_name);
        tree.Insert(second_name, name);
    }
}

void WorkWithRequests(SplayTree<std::string>& tree) {
    size_t count_of_requests;
    std::cin >> count_of_requests;
    std::string key;
    for (size_t i = 0; i < count_of_requests; ++i) {
        std::cin >> key;
        std::cout << tree.Find(key).second << "\n";
    }
}

int main() {
    SplayTree<std::string> tree;
    InputData(tree);
    WorkWithRequests(tree);
}
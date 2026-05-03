
#include <iostream>
#include <string>

struct SplayTree {
private:
    struct Node {
        std::string key;
        std::string value;
        Node* left;
        Node* right;

        Node(std::string key, std::string value) : key(key), value(value), left(nullptr), right(nullptr) {}
    };

    Node* root_;

    Node* Zig(Node* x) {
        Node* y = x->left;
        if (!y) return x;
        x->left = y->right;
        y->right = x;
        return y;
    }

    Node* Zag(Node* x) {
        Node* y = x->right;
        if (!y) return x;
        x->right = y->left;
        y->left = x;
        return y;
    }

    Node* ZigZig(Node* x) {
        if (x && x->left) {
            x->left = Zig(x->left);
        }
        return Zig(x);
    }

    Node* ZagZag(Node* x) {
        if (x && x->right) {
            x->right = Zag(x->right);
        }
        return Zag(x);
    }

    Node* ZigZag(Node* x) {
        if (x && x->left) {
            x->left = Zag(x->left);
        }
        return Zig(x);
    }

    Node* ZagZig(Node* x) {
        if (x && x->right) {
            x->right = Zig(x->right);
        }
        return Zag(x);
    }

    Node* Splay(Node* root, const std::string& key) {
        if (!root || root->key == key) {
            return root;
        }

        if (key < root->key) {
            if (!root->left) {
                return root;
            }
            if (key < root->left->key) { // zigzig
                root = ZigZig(root);
            }
            else if (key > root->left->key) { // zigzag
                root = ZigZag(root);
            }
            return root->left ? Zig(root) : root;
        }
        else {
            if (!root->right) {
                return root;
            }
            if (key > root->right->key) { // zagzag
                root = ZagZag(root);
            }
            else if (key < root->right->key) { // zagzig
                root = ZagZig(root);
            }
            return root->right ? Zag(root) : root;
        }
    }

public:
    SplayTree() : root_(nullptr) {}

    void Insert(std::string key, std::string value) {
        if (!root_) {
            root_ = new Node(key, value);
            return;
        }

        root_ = Splay(root_, key);

        if (root_->key == key) {
            root_->value = value; 
            return;
        }

        Node* newNode = new Node(key, value);
        if (key < root_->key) {
            newNode->right = root_;
            newNode->left = root_->left;
            root_->left = nullptr;
        }
        else {
            newNode->left = root_;
            newNode->right = root_->right;
            root_->right = nullptr;
        }
        root_ = newNode;
    }

    std::string Find(const std::string& key) {
        root_ = Splay(root_, key);
        if (root_ != nullptr && root_->key == key) {
            return root_->value;
        }
        return "";
    }
};

int main() {
    SplayTree tree;
    int num;
    std::cin >> num;
    std::string name, car;
    for (int i = 0; i < num; i++) {
        std::cin >> name >> car;
        tree.Insert(name, car);
        tree.Insert(car, name);
    }

    std::cin >> num;
    std::string tmp;
    for (int i = 0; i < num; i++) {
        std::cin >> tmp;
        std::cout << tree.Find(tmp) << std::endl;
    }

    return 0;
}

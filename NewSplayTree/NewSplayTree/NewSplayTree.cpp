#include <iostream>

struct SplayTree {
 private:
  struct Node {
    std::string* key;
    std::string* value;

    Node* left;
    Node* right;
    Node* parent;

    void SetLeft(Node* node) {
      left = node;
      if (node != nullptr) {
        node->parent = this;
      }
    }

    void SetRight(Node* node) {
      right = node;
      if (node != nullptr) {
        node->parent = this;
      }
    }

    Node(std::string* key, std::string* value)
        : key(key),
          value(value),
          left(nullptr),
          right(nullptr),
          parent(nullptr) {}

    ~Node() {
      delete left;
      delete right;
      delete key;
    }
  };

  Node* root_;

  void LeftRotate(Node* node) {
    Node* parent = node->parent;
    Node* grand_parent = parent->parent;
    Node* tmp = node->right;
    node->SetRight(parent);
    parent->SetLeft(tmp);

    if (grand_parent == nullptr) {
      root_ = node;
      node->parent = nullptr;
    } else if (grand_parent->left == parent) {
      grand_parent->SetLeft(node);
    } else {
      grand_parent->SetRight(node);
    }
  }

  void RightRotate(Node* node) {
    Node* parent = node->parent;
    Node* grand_parent = parent->parent;
    Node* tmp = node->left;
    node->SetLeft(parent);
    parent->SetRight(tmp);

    if (grand_parent == nullptr) {
      root_ = node;
      node->parent = nullptr;
    } else if (grand_parent->left == parent) {
      grand_parent->SetLeft(node);
    } else {
      grand_parent->SetRight(node);
    }
  }

  void Zig(Node* node) {
    if (node->parent->left == node) {
      LeftRotate(node);
    } else {
      RightRotate(node);
    }
  }

  void ZigZig(Node* node) {
    Zig(node->parent);
    Zig(node);
  }

  void ZigZag(Node* node) {
    Zig(node);
    Zig(node);
  }

  void Splay(Node* node) {
    if (node == root_) {
      return;
    }
    if (node->parent == root_) {
      Zig(node);
    } else {
      bool rot1 = (node->parent->left == node);
      bool rot2 = (node->parent->parent->left == node->parent);
      if (rot1 == rot2) {
        ZigZig(node);
      } else {
        ZigZag(node);
      }
    }
    Splay(node);
  }

  void Insert(Node* node, std::string* key, std::string* value) {
    if (node == nullptr) {
      root_ = new Node(key, value);
      return;
    }
    if (*key > *(node->key)) {
      if (node->right == nullptr) {
        node->SetRight(new Node(key, value));
        Splay(node->right);
      } else {
        Insert(node->right, key, value);
      }
    } else if (*key < *(node->key)) {
      if (node->left == nullptr) {
        node->SetLeft(new Node(key, value));
        Splay(node->left);
      } else {
        Insert(node->left, key, value);
      }
    }
  }

  std::string Find(Node* node, std::string* key) {
    if (node == nullptr) {
      return "";
    }
    if (*(node->key) < *key) {
      return Find(node->right, key);
    }
    if (*(node->key) > *key) {
      return Find(node->left, key);
    }
    Splay(node);
    return *(node->value);
  }

 public:
  void Insert(std::string* key, std::string* value) {
    Insert(root_, key, value);
  }

  std::string Find(std::string* key) { return Find(root_, key); }

  SplayTree() : root_(nullptr) {}

  ~SplayTree() { delete root_; }
};

int main() {
  SplayTree tree = SplayTree();
  int num;
  std::cin >> num;
  std::string* name;
  std::string* second_name;
  for (int i = 0; i < num; i++) {
    name = new std::string();
    second_name = new std::string();
    std::cin >> *name >> *second_name;
    tree.Insert(name, second_name);
    tree.Insert(second_name, name);
  }
  std::cin >> num;
  std::string* key = new std::string();
  for (int i = 0; i < num; i++) {
    std::cin >> *key;
    std::cout << tree.Find(key) << "\n";
  }
  delete key;
}

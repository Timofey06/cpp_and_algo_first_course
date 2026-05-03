#include <iostream>

class AVLTree {
 private:
  struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) : data(value), left(nullptr), right(nullptr), height(1) {}

    ~Node() {
      delete left;
      delete right;
    }
  };

  Node* root_;

  static int Height(Node* node) { return node != nullptr ? node->height : 0; }

  static int BalanceFactor(Node* node) {
    return Height(node->left) - Height(node->right);
  }

  static void UpdateHeight(Node* node) {
    node->height = 1 + std::max(Height(node->left), Height(node->right));
  }

  static Node* RightRotate(Node* root) {
    Node* nroot = root->left;
    if (nroot == nullptr) {
      return root;
    }
    Node* nleft = nroot->right;

    nroot->right = root;
    root->left = nleft;

    UpdateHeight(root);
    UpdateHeight(nroot);
    return nroot;
  }

  static Node* LeftRotate(Node* root) {
    Node* nroot = root->right;
    if (nroot == nullptr) {
      return root;
    }
    Node* nright = nroot->left;

    nroot->left = root;
    root->right = nright;

    UpdateHeight(nroot);
    UpdateHeight(root);
    return nroot;
  }

  static Node* Insert(Node* node, int value) {
    if (node == nullptr) {
      return new Node(value);
    }

    if (value < node->data) {
      node->left = Insert(node->left, value);
    } else if (value > node->data) {
      node->right = Insert(node->right, value);
    } else {
      return node;
    }

    UpdateHeight(node);

    int balance = BalanceFactor(node);
    if (balance > 1 && value < node->left->data) {
      return RightRotate(node);
    }
    if (balance < -1 && value > node->right->data) {
      return LeftRotate(node);
    }
    if (balance > 1 && value > node->left->data) {
      node->left = LeftRotate(node->left);
      return RightRotate(node);
    }
    if (balance < -1 && value < node->right->data) {
      node->right = RightRotate(node->right);
      return LeftRotate(node);
    }

    return node;
  }

  static int Next(Node* node, int value, int last) {
    if (node == nullptr) {
      return last;
    }
    if (node->data < value) {
      return Next(node->right, value, last);
    }
    if (node->data > value) {
      return Next(node->left, value, node->data);
    }
    return value;
  }

 public:
  AVLTree() : root_(nullptr) {}

  void Insert(int value) { root_ = Insert(root_, value); }

  int Next(int value) { return Next(root_, value, -1); }

  ~AVLTree() { delete root_; }
};

int main() {
  int num;
  std::cin >> num;
  AVLTree tree = AVLTree();
  char operation;
  char last_char = '+';
  int msec;
  int last_find = 0;
  const int kMod = 1000000000;
  for (int i = 0; i < num; i++) {
    std::cin >> operation >> msec;
    if (operation == '+') {
      if (last_char == '?') {
        msec += last_find;
        msec %= kMod;
      }
      tree.Insert(msec);
    }
    if (operation == '?') {
      last_find = tree.Next(msec);
      std::cout << last_find << "\n";
    }
    last_char = operation;
  }
}

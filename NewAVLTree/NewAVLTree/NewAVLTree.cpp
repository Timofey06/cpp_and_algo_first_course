#include <iostream>

class AVLTree {
 private:
  struct Node {
    long long data;
    Node* left;
    Node* right;
    long long height;

    Node(long long value)
        : data(value), left(nullptr), right(nullptr), height(1) {}

    ~Node() {
      delete left;
      delete right;
    }
  };

  Node* root_;

  static long long Height(Node* node) {
    return node != nullptr ? node->height : 0;
  }

  static long long BalanceFactor(Node* node) {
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

    UpdateHeight(root);
    UpdateHeight(nroot);
    return nroot;
  }

  static Node* Insert(Node* node, long long value) {
    if (node == nullptr) {
      Node* tmp = new Node(value);
      UpdateHeight(tmp);
      return tmp;
    }

    if (value < node->data) {
      node->left = Insert(node->left, value);
    } else if (value > node->data) {
      node->right = Insert(node->right, value);
    } else {
      return node;
    }

    return FixUp(node);
  }

  static Node* FixUp(Node* node) {
    UpdateHeight(node);

    long long balance = BalanceFactor(node);

    if (balance > 1 && BalanceFactor(node->left) >= 0) {
      return RightRotate(node);
    }

    if (balance > 1 && BalanceFactor(node->left) < 0) {
      node->left = LeftRotate(node->left);
      return RightRotate(node);
    }

    if (balance < -1 && BalanceFactor(node->right) <= 0) {
      return LeftRotate(node);
    }

    if (balance < -1 && BalanceFactor(node->right) > 0) {
      node->right = RightRotate(node->right);
      return LeftRotate(node);
    }

    return node;
  }

  static long long SumInRange(Node* node, long long left, long long right) {
    if (node == nullptr) {
      return 0;
    }

    if (node->data < left) {
      return SumInRange(node->right, left, right);
    }

    if (node->data > right) {
      return SumInRange(node->left, left, right);
    }

    return node->data + SumInRange(node->left, left, right) +
           SumInRange(node->right, left, right);
  }

 public:
  AVLTree() : root_(nullptr) {}

  void Insert(long long value) { root_ = Insert(root_, value); }

  long long Sum(long long left, long long right) {
    return SumInRange(root_, left, right);
  }

  ~AVLTree() { delete root_; }
};

int main() {
  long long num;
  std::cin >> num;
  AVLTree tree = AVLTree();
  char operation;
  char last_char = '+';
  long long msec;
  long long msec2;
  long long last_find = 0;
  const long long kMod = 1000000000;
  for (long long i = 0; i < num; i++) {
    std::cin >> operation >> msec;
    if (operation == '+') {
      if (last_char == '?') {
        msec += last_find;
        msec %= kMod;
      }
      tree.Insert(msec);
    }
    if (operation == '?') {
      std::cin >> msec2;
      last_find = tree.Sum(msec, msec2);
      std::cout << last_find << "\n";
    }
    last_char = operation;
  }
}
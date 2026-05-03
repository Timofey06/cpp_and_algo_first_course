#include <iostream>
#include <string>

const int kMod = 1000000000;

class AVLTree {
 private:
  struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
    int left_count;
    int right_count;

    Node(int value)
        : data(value),
          left(nullptr),
          right(nullptr),
          height(1),
          left_count(0),
          right_count(0) {}

    ~Node() {
      delete left;
      delete right;
    }
  };

  Node* root_;

  static int Height(Node* node) { return node != nullptr ? node->height : 0; }

  static Node* Kth(Node* node, int value) {
    if (node == nullptr) {
      return node;
    }
    if (value > node->left_count) {
      return Kth(node->right, value - node->left_count - 1);
    }
    if (value < node->left_count) {
      return Kth(node->left, value);
    }
    return node;
  }

  static int BalanceFactor(Node* node) {
    return Height(node->left) - Height(node->right);
  }

  static void UpdateHeight(Node* node) {
    node->height = 1 + std::max(Height(node->left), Height(node->right));
    node->left_count = (node->left != nullptr) ? node->left->left_count +
                                                     node->left->right_count + 1
                                               : 0;
    node->right_count =
        (node->right != nullptr)
            ? node->right->left_count + node->right->right_count + 1
            : 0;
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

  static Node* Insert(Node* node, int value) {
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

  static bool Exist(Node* node, int value) {
    if (node == nullptr) {
      return false;
    }

    if (node->data == value) {
      return true;
    }
    if (node->data > value) {
      return Exist(node->left, value);
    }
    return Exist(node->right, value);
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

  static int Prev(Node* node, int value, int last) {
    if (node == nullptr) {
      return last;
    }
    if (node->data < value) {
      return Prev(node->right, value, node->data);
    }
    if (node->data > value) {
      return Prev(node->left, value, last);
    }
    return value;
  }

  static Node* FixUp(Node* node) {
    UpdateHeight(node);

    int balance = BalanceFactor(node);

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

  static Node* Delete(Node* node, int value) {
    if (node == nullptr) {
      return node;
    }

    if (value < node->data) {
      node->left = Delete(node->left, value);
    } else if (value > node->data) {
      node->right = Delete(node->right, value);
    } else {
      if (node->left == nullptr) {
        Node* temp = node->right;
        node->right = nullptr;
        node->left = nullptr;
        delete node;
        return temp;
      }
      if (node->right == nullptr) {
        Node* temp = node->left;
        node->right = nullptr;
        node->left = nullptr;
        delete node;
        return temp;
      }

      Node* temp = node->right;
      while (temp != nullptr && temp->left != nullptr) {
        temp = temp->left;
      }

      node->data = temp->data;
      node->right = Delete(node->right, temp->data);
    }

    return FixUp(node);
  }

  static int SumInRange(Node* node, int left, int right) {
      if (node == nullptr) {
          return 0;
      }

      if (node->data < left) {
          return SumInRange(node->right, left, right);
      }

      if (node->data > right) {
          return SumInRange(node->left, left, right);
      }


      return node->data + SumInRange(node->left, left, right) + SumInRange(node->right, left, right);
  }

  static int LoverBound(Node* node) {
      return node->left_count;
  }

 public:
  AVLTree() : root_(nullptr) {}

  void Insert(int value) { root_ = Insert(root_, value); }

  int Next(int value) { return Next(root_, value, -1 * (kMod + 1)); }

  int Prev(int value) { return Prev(root_, value, -1 * (kMod + 1)); }

  bool Exist(int value) { return Exist(root_, value); }

  void Delete(int value) { root_ = Delete(root_, value); }

  int Kth(int value) {
    Node* tmp = Kth(root_, value);
    if (tmp == nullptr) {
      return -1 * (kMod + 1);
    }
    return tmp->data;
  }

  int Sum(int left, int right) {
      return SumInRange(root_, left, right);
  }

  ~AVLTree() { delete root_; }
};

void WorkWithCommand(AVLTree* tree, std::string command, int param) {
  if (command[0] == 'i') {
    tree->Insert(param);
  } else if (command[0] == 'd') {
    tree->Delete(param);
  } else if (command[0] == 'e') {
    bool flag = tree->Exist(param);
    std::cout << (flag ? "true\n" : "false\n");
  } else if (command[0] == 'n') {
    int tmp = tree->Next(param);
    bool flag = tmp > -1 * kMod;
    if (flag) {
      std::cout << tmp << "\n";
    } else {
      std::cout << "none\n";
    }
  } else if (command[0] == 'p') {
    int tmp = tree->Prev(param);
    bool flag = tmp > -1 * kMod;
    if (flag) {
      std::cout << tmp << "\n";
    } else {
      std::cout << "none\n";
    }
  } else {
    int tmp = tree->Kth(param);
    bool flag = tmp > -1 * kMod;
    if (flag) {
      std::cout << tmp << "\n";
    } else {
      std::cout << "none\n";
    }
  }
}

int main() {
  AVLTree* tree = new AVLTree();
  const int kCount = 100000;
  std::string command;
  int param;
  int counter = 1;
  while (std::cin >> command && counter <= kCount) {
    std::cin >> param;
    WorkWithCommand(tree, command, param);
    ++counter;
  }
  delete tree;
}

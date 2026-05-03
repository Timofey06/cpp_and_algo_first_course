#include <iostream>

struct Node {
 private:
  int key_;
  int prior_;
  Node* right_;
  Node* left_;
  Node* root_;

 public:
  int GetKey() const { return key_; }
  int GetPrior() const { return prior_; }
  Node* GetRight() const { return right_; }
  Node* GetLeft() const { return left_; }
  Node* GetRoot() const { return root_; }
  void SetRight(Node* tree) {
    if (tree == nullptr) {
      return;
    }
    right_ = tree;
    tree->root_ = this;
  }
  void SetLeft(Node* tree) {
    if (tree == nullptr) {
      return;
    }
    left_ = tree;
    tree->root_ = this;
  }
  explicit Node(int key)
      : key_(key),
        prior_(rand()),
        right_(nullptr),
        left_(nullptr),
        root_(nullptr) {}
  explicit Node(int key, int prior)
      : key_(key),
        prior_(prior),
        right_(nullptr),
        left_(nullptr),
        root_(nullptr) {}
  ~Node() {
    delete right_;
    delete left_;
  }
  Node* Merge(Node* tree1, Node* tree2) {
    if (tree1 == nullptr) {
      return tree2;
    }
    if (tree2 == nullptr) {
      return tree1;
    }

    if (tree1->prior_ <= tree2->prior_) {
      tree1->SetRight(Merge(tree1->right_, tree2));
      return tree1;
    }

    tree2->SetLeft(Merge(tree2->left_, tree1));
    return tree2;
  }
  std::pair<Node*, Node*> Split(Node* tree, int key) {
    if (tree == nullptr) {
      return std::pair<Node*, Node*>{0, 0};
    }

    if (tree->key_ <= key) {
      std::pair<Node*, Node*> pair = Split(tree->right_, key);
      tree->SetRight(pair.first);
      tree->root_ = nullptr;
      if (pair.second != nullptr) {
        pair.second->root_ = nullptr;
      }
      return std::pair<Node*, Node*>{tree, pair.second};
    }
    std::pair<Node*, Node*> pair = Split(tree->left_, key);
    tree->SetLeft(pair.second);
    tree->root_ = nullptr;
    if (pair.first != nullptr) {
      pair.first->root_ = nullptr;
    }
    return std::pair<Node*, Node*>{pair.first, tree};
  }
  void Insert(Node* tree, int key) {
    if (tree == nullptr) {
      return;
    }
    std::pair<Node*, Node*> pair = Split(tree, key);
    Node* tmp = new Node(key);
    tree = Merge(pair.first, Merge(tmp, pair.second));
    if (tree == nullptr) {
      return;
    }
  }
  void Erase(Node* tree, int key) {
    if (tree == nullptr) {
      return;
    }
    Node* correct = tree->Find(key);
    Node* root = correct->root_;
    correct = Merge(correct->left_, correct->right_);
    correct->root_ = root;
  }
  Node* Find(int key) {
    if (key_ == key) {
      return this;
    }
    if (key_ < key && right_ != nullptr) {
      return right_->Find(key);
    }
    if (key_ > key && left_ != nullptr) {
      return left_->Find(key);
    }
    return nullptr;
  }
  void Print() const {
    if (left_ != nullptr) {
      left_->Print();
    }
    int left = left_ == nullptr ? 0 : left_->key_;
    int right = right_ == nullptr ? 0 : right_->key_;
    int root = root_ == nullptr ? 0 : root_->key_;
    std::cout << root << " " << left << " " << right << "\n";
    if (right_ != nullptr) {
      right_->Print();
    }
  }
};

Node* ConstructDecrtTree(int* priors, int lenght) {
  Node* last = new Node(1, priors[0]);
  Node* root = last;
  for (int i = 1; i < lenght; i++) {
    Node* tmp = new Node(i + 1, priors[i]);
    if (last->GetPrior() < priors[i]) {
      Node* last_right = last->GetRight();
      if (last_right == nullptr) {
        last->SetRight(tmp);
        last = tmp;
      } else {
        last->SetRight(tmp);
        last = tmp;
        last->SetLeft(last_right);
      }
    } else if (last->GetRoot() == nullptr) {
      root = tmp;
      root->SetLeft(last);
      last = root;
    } else {
      delete tmp;
      last = last->GetRoot();
      i--;
    }
  }
  return root;
}

int main() {
  int num;
  std::cin >> num;
  int* keys = new int[num]{0};
  int* priors = new int[num]{0};
  std::cin >> keys[0] >> priors[0];
  ++keys[0];
  for (int i = 1; i < num; i++) {
    std::cin >> keys[i] >> priors[i];
  }

  Node* tree = ConstructDecrtTree(priors, num);
  std::cout << "YES\n";
  tree->Print();
  delete tree;
  delete[] keys;
  delete[] priors;
}
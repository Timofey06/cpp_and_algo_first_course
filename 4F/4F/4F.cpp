#include <iostream>
const int kMaxint = 1000000001;
class Treap {
 private:
  int key_;
  int value_;
  Treap* left_;
  Treap* right_;
  int size_ = 1;
  int min_;

 public:
  static Treap* Merge(Treap* left, Treap* right) {
    if (left == nullptr) {
      return right;
    }
    if (right == nullptr) {
      return left;
    }
    if (left->key_ > right->key_) {
      left->right_ = Merge(left->right_, right);
      left->Recalc();
      return left;
    }
    right->left_ = Merge(left, right->left_);
    right->Recalc();
    return right;
  }
  static int SizeOf(Treap* treap) {
    return treap == nullptr ? 0 : treap->size_;
  }
  static int MinOf(Treap* treap) {
    return treap == nullptr ? kMaxint : treap->min_;
  }
  int MinOn(int left, int right) {
    Treap* left_treap = nullptr;
    Treap* mid = nullptr;
    Treap* right_treap = nullptr;
    Split(this, left, left_treap, right_treap);
    Split(right_treap, right - left, mid, right_treap);
    int res = MinOf(mid);
    Treap* tmp = Merge(left_treap, Merge(mid, right_treap));
    key_ = tmp->key_;
    value_ = tmp->value_;
    left_ = tmp->left_;
    right_ = tmp->right_;
    return res;
  }
  void Recalc() {
    size_ = SizeOf(left_) + SizeOf(right_) + 1;
    min_ = std::min(value_, std::min(MinOf(left_), MinOf(right_)));
  }
  static void Split(Treap* ttt, int num, Treap*& tt1, Treap*& tt2) {
    if (ttt == nullptr) {
      tt1 = tt2 = nullptr;
      return;
    }
    if (SizeOf(ttt->left_) < num) {
      Split(ttt->right_, num - SizeOf(ttt->left_) - 1, ttt->right_, tt2);
      tt1 = ttt;
    } else {
      Split(ttt->left_, num, tt1, ttt->left_);
      tt2 = ttt;
    }
    ttt->Recalc();
  }
  Treap* Add(int pos, int value) {
    Treap* left = nullptr;
    Treap* right = nullptr;
    Split(this, pos, left, right);
    Treap* mid = new Treap(rand(), value);
    return Merge(Merge(left, mid), right);
  }
  Treap(int key, int value, Treap* left = nullptr, Treap* right = nullptr)
      : key_(key), value_(value), left_(left), right_(right) {
    min_ = value_;
  }
  ~Treap() {
    delete left_;
    delete right_;
  }
};

int main() {
  int num;
  std::cin >> num;
  int first;
  int second;
  char aaa;
  Treap* treap = nullptr;
  for (int i = 0; i < num; i++) {
    std::cin >> aaa;
    std::cin >> first >> second;
    if (aaa == '+') {
      if (treap == nullptr) {
        treap = new Treap(first, second);
      } else {
        treap = treap->Add(first, second);
      }
    } else {
      if (treap != nullptr) {
        std::cout << treap->MinOn(first - 1, second) << "\n";
      }
    }
  }
  delete treap;
}
#include <iostream>
#include <type_traits>

template <typename T, T x>
struct integral_type {
  static constexpr T value = x;
};

template <bool b>
using bool_const = integral_type<bool, b>;

using false_type = bool_const<false>;
using true_type = bool_const<true>;

template <typename T, typename U>
struct is_same : false_type {};

template <typename T>
struct is_same<T, T> : true_type {};

template <typename First, typename Second, typename... Others>
struct is_same_many {
  static constexpr bool value = is_same<First, Second>::value && is_same_many<Second, Others...>::value;
};

template <typename PreLast, typename Last>
struct is_same_many<PreLast, Last> {
  static constexpr bool value = is_same<PreLast, Last>::value;
};

template <typename T>
struct remove_const {
  using type = T;
};
template <typename T>
struct remove_const<const T> {
  using type = T;
};

struct Base {
  virtual void foo() = 0;
};

void Base::foo() {
  std::cout << 'B';
}

struct Derrived : Base {
  void foo() override {
	std::cout << 'D';
  }
  void foo2() {
	Base::foo();
  }
};

#include <iterator>

template <typename Iterator, typename IteratorCategory>
void helper(Iterator& iter, int n, IteratorCategory) {
	for (int i = 0; i < n; ++i) {
		++iter;
	}
}

template <typename Iterator>
void helper(Iterator& iter, int n, std::random_access_iterator_tag) {
	iter += n;
}

template <typename Iterator>
void my_advance(Iterator& iter, int n) {
	helper(iter, n, typename std::iterator_traits<Iterator>::iterator_category());
}

template <bool B, typename = void>
struct enable_if {};

template <typename T>
struct enable_if<true, T> {
	using type = T;
};

template <bool B, typename T = void>
using enable_if_t = typename enable_if<B, T>::type;


template <typename T, enable_if_t<std::is_class_v<std::remove_reference_t<T>>, bool> = true>
void g(const T&) {
	std::cout << 1;
}

template <typename T, enable_if_t<!std::is_class_v<std::remove_reference_t<T>>, bool> = true>
void g(const T&) {
	std::cout << 2;
}



int main() {


	g(2);










  static_assert(is_same_many<int, int, int>::value);
  remove_const<const int>::type a = 1;
  a++;
  remove_const<int>::type b = 1;
  b++;

  Derrived d;
  Base* base = &d;
  base->foo();
  d.foo2();
  d.Base::foo();

  int c = 2;
  auto l1 = [=]() mutable {c++;};
  l1();
  std::cout << c;
  auto l2 = [&]() {c++; };
  l2();
  std::cout << c;


}

#include <iostream>

template <typename T>
struct V1 {
  T* pointer = nullptr;
};

template <typename T, typename Y>
struct V2 : V1<T> {
  V2(T* ptr) : V1() {
    V2::V1.pointer = ptr;
  }
};


int main()
{
    std::cout << "Hello World!\n";
}

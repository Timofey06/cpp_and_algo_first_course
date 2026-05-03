#include <iostream>

class BaseController {

};

class MController : BaseController {

};

class DController : BaseController {

};

class AController : BaseController {

};

template <typename T> 
class SharedPtr {
public:
  SharedPtr();
  template <typename Y>
  SharedPtr(Y* ptr);
  template <typename Y, typename Deleter>
  SharedPtr(Y* ptr, Deleter d);
  template<typename Y, typename Deleter, typename Alloc>
  SharedPtr(Y* ptr, Deleter d, Alloc alloc);
  SharedPtr(const SharedPtr& other);
  SharedPtr(SharedPtr&& other);
  SharedPtr& operator=(const SharedPtr& other);
  SharedPtr& operator=(SharedPtr&& other);

  T* get();
  T& operator*();
  const T& operator*() const;
  T* operator->() const;
  size_t use_count() const;

  BaseController* controller;
};

class WeakPtr {

};

template <typename T>
bool operator==(const SharedPtr<T>& first, const SharedPtr<T>& second);
template <typename T>
std::strong_ordering operator<=>(const SharedPtr<T>& first, const SharedPtr<T>& second);

template <typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args);
template <typename T>
SharedPtr<T> make_shared(size_t count);
template <typename T>
SharedPtr<T> make_shared();

template <typename T, typename Alloc, typename... Args>
SharedPtr<T> allocate_shared(const Alloc& alloc, Args&&... args);
template <typename T, typename Alloc>
SharedPtr<T> allocate_shared(const Alloc& alloc, std::size_t count);
template <typename T, typename Alloc>
SharedPtr<T> allocate_shared(const Alloc& alloc);

template <typename Deleter, typename T>
Deleter* get_deleter(const SharedPtr<T>& p);

int main()
{
    std::cout << "Hello World!\n";
}
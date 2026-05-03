#include <cstddef>
#include <iostream>
#include <memory>
#include <new>

struct BaseControllBlock {
  virtual void destroy() = 0;
  virtual void deallocate() = 0;
  virtual void* get_ptr() = 0;

  size_t share_count = 0;
  size_t weak_count = 0;
};

template <typename T, typename Y = T, typename Deleter = std::default_delete<Y>,
          typename Alloc = std::allocator<int>>
struct OutPlaceControllBlock : public BaseControllBlock {
  using AllocTraits = typename std::allocator_traits<Alloc>;
  using SelfAlloc = typename AllocTraits::template rebind_alloc<
      OutPlaceControllBlock<T, Y, Deleter, Alloc>>;
  using SelfAllocTraits = typename AllocTraits::template rebind_traits<
      OutPlaceControllBlock<T, Y, Deleter, Alloc>>;

  OutPlaceControllBlock(Y* ptr, Deleter del = Deleter(), Alloc alloc = Alloc());
  void destroy() override;
  void deallocate() override;
  void* get_ptr() override { return pointer; }

  T* pointer;
  [[no_unique_address]] Deleter del;
  [[no_unique_address]] SelfAlloc alloc;
};

#pragma region OutPlaceControllBlock
template <typename T, typename Y, typename Deleter, typename Alloc>
OutPlaceControllBlock<T, Y, Deleter, Alloc>::OutPlaceControllBlock(Y* ptr,
                                                                   Deleter del,
                                                                   Alloc alloc)
    : del(del), alloc(alloc) {
  pointer = ptr;
  ++BaseControllBlock::share_count;
}

template <typename T, typename Y, typename Deleter, typename Alloc>
void OutPlaceControllBlock<T, Y, Deleter, Alloc>::destroy() {
  if (BaseControllBlock::share_count == 0) {
    del.operator()(static_cast<Y*>(pointer));
  }
}

template <typename T, typename Y, typename Deleter, typename Alloc>
void OutPlaceControllBlock<T, Y, Deleter, Alloc>::deallocate() {
  if (BaseControllBlock::share_count == 0 &&
      BaseControllBlock::weak_count == 0) {
    SelfAllocTraits::destroy(alloc, this);
    SelfAllocTraits::deallocate(alloc, this, 1);
  }
}
#pragma endregion

template <typename T, typename Alloc>
struct InPlaceControllBlock : BaseControllBlock {
  using AllocTraits = typename std::allocator_traits<Alloc>;
  using SelfAlloc = typename AllocTraits::template rebind_alloc<
      InPlaceControllBlock<T, Alloc>>;
  using SelfAllocTraits = typename AllocTraits::template rebind_traits<
      InPlaceControllBlock<T, Alloc>>;
  using TAlloc = typename std::allocator<T>;
  using TAllocTraits = typename std::allocator_traits<TAlloc>;
  template <typename... Args>
  InPlaceControllBlock(Args&&... args);
  void destroy() override;
  void deallocate() override;
  void* get_ptr() override { return pointer; }

  T* pointer;
  alignas(T) std::byte value[sizeof(T)];
  [[no_unique_address]] SelfAlloc alloc;
};

#pragma region InPlaceControllBlock
template <typename T, typename Alloc>
template <typename... Args>
InPlaceControllBlock<T, Alloc>::InPlaceControllBlock(Args&&... args) {
  pointer = reinterpret_cast<T*>(&value);
  TAlloc t_alloc;
  TAllocTraits::construct(t_alloc, pointer, std::forward<Args>(args)...);
  ++BaseControllBlock::share_count;
}

template <typename T, typename Alloc>
void InPlaceControllBlock<T, Alloc>::destroy() {
  if (BaseControllBlock::share_count == 0) {
    TAlloc t_alloc;
    TAllocTraits::destroy(t_alloc, pointer);
  }
}

template <typename T, typename Alloc>
void InPlaceControllBlock<T, Alloc>::deallocate() {
  if (BaseControllBlock::share_count == 0 &&
      BaseControllBlock::weak_count == 0) {
    SelfAllocTraits::destroy(alloc, this);
    SelfAllocTraits::deallocate(alloc, this, 1);
  }
}
#pragma endregion

template <typename T>
class SharedPtr {
 public:
  template <typename Y, typename... Args>
  friend SharedPtr<Y> MakeShared(Args&&... args);

  template <typename Y, typename Alloc, typename... Args>
  friend SharedPtr<Y> AllocateShared(Alloc alloc, Args&&... args);

  template <typename Y>
  friend class WeakPtr;

  template <typename Y>
  friend class SharedPtr;

  SharedPtr() = default;
  SharedPtr(std::nullptr_t) : ptr_(nullptr) {}
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  explicit SharedPtr(Y* ptr) : ptr_(new OutPlaceControllBlock<T, Y>(ptr)) {}
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  SharedPtr(const SharedPtr<Y>& other);
  SharedPtr(const SharedPtr<T>& other);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  SharedPtr(SharedPtr<Y>&& other);
  SharedPtr(SharedPtr<T>&& other) { *this = std::move(other); }
  template <typename Y, typename Deleter>
    requires std::is_convertible_v<Y*, T*>
  SharedPtr(Y* ptr, Deleter deleter)
      : ptr_(new OutPlaceControllBlock<T, Y, Deleter>(ptr, deleter)) {}
  template <typename Y, typename Deleter, typename Alloc>
    requires std::is_convertible_v<Y*, T*>
  SharedPtr(Y* ptr, Deleter deleter, Alloc alloc);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  SharedPtr& operator=(const SharedPtr<Y>& other);
  SharedPtr& operator=(const SharedPtr<T>& other);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  SharedPtr& operator=(SharedPtr<Y>&& other);
  SharedPtr& operator=(SharedPtr<T>&& other);
  ~SharedPtr() { unshare(); }
  size_t use_count() const;
  T* get() const;
  T& operator*() { return *(reinterpret_cast<T*>(ptr_->get_ptr())); }
  const T& operator*() const;
  T* operator->() const;
  void reset() { *this = SharedPtr<T>(); }
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  void reset(Y* ptr);
  template <typename Y, typename Deleter>
    requires std::is_convertible_v<Y*, T*>
  void reset(Y* ptr, Deleter deleter);
  template <typename Y, typename Deleter, typename Alloc>
    requires std::is_convertible_v<Y*, T*>
  void reset(Y* ptr, Deleter deleter, Alloc alloc);

 private:
  void unshare();

  BaseControllBlock* ptr_ = nullptr;
};

#pragma region Shared
template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
SharedPtr<T>::SharedPtr(const SharedPtr<Y>& other) : ptr_(other.ptr_) {
  ++(ptr_->BaseControllBlock::share_count);
}

template <typename T>
SharedPtr<T>::SharedPtr(const SharedPtr<T>& other) : ptr_(other.ptr_) {
  ++(ptr_->BaseControllBlock::share_count);
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
SharedPtr<T>::SharedPtr(SharedPtr<Y>&& other) {
  *this = std::move(other);
}

template <typename T>
template <typename Y, typename Deleter, typename Alloc>
  requires std::is_convertible_v<Y*, T*>
SharedPtr<T>::SharedPtr(Y* ptr, Deleter deleter, Alloc alloc) {
  using Block = OutPlaceControllBlock<T, Y, Deleter, Alloc>;
  typename Block::SelfAlloc block_alloc(alloc);
  auto tmp = Block::SelfAllocTraits::allocate(block_alloc, 1);
  Block::SelfAllocTraits::construct(block_alloc, tmp, ptr, deleter, alloc);
  ptr_ = tmp;
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr<Y>& other) {
  SharedPtr<T> copy(other);
  std::swap(ptr_, copy.ptr_);
  return *this;
}

template <typename T>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr<T>& other) {
  SharedPtr<T> copy(other);
  std::swap(ptr_, copy.ptr_);
  return *this;
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<Y>&& other) {
  unshare();
  ptr_ = std::move(other.ptr_);
  other.ptr_ = nullptr;
  return *this;
}

template <typename T>
SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<T>&& other) {
  unshare();
  ptr_ = std::move(other.ptr_);
  other.ptr_ = nullptr;
  return *this;
}

template <typename T>
size_t SharedPtr<T>::use_count() const {
  if (ptr_ == nullptr) {
    return 0;
  }
  return ptr_->BaseControllBlock::share_count;
}

template <typename T>
T* SharedPtr<T>::get() const {
  if (ptr_ == nullptr) {
    return nullptr;
  }
  return reinterpret_cast<T*>(ptr_->get_ptr());
}

template <typename T>
const T& SharedPtr<T>::operator*() const {
  return *(reinterpret_cast<T*>(ptr_->get_ptr()));
}

template <typename T>
T* SharedPtr<T>::operator->() const {
  if (ptr_ == nullptr) {
    return nullptr;
  }
  return reinterpret_cast<T*>(ptr_->get_ptr());
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
void SharedPtr<T>::reset(Y* ptr) {
  *this = SharedPtr<T>(ptr);
}

template <typename T>
template <typename Y, typename Deleter>
  requires std::is_convertible_v<Y*, T*>
void SharedPtr<T>::reset(Y* ptr, Deleter deleter) {
  *this = SharedPtr<T>(ptr, deleter);
}

template <typename T>
template <typename Y, typename Deleter, typename Alloc>
  requires std::is_convertible_v<Y*, T*>
void SharedPtr<T>::reset(Y* ptr, Deleter deleter, Alloc alloc) {
  *this = SharedPtr<T>(ptr, deleter, alloc);
}

template <typename T>
void SharedPtr<T>::unshare() {
  if (ptr_ != nullptr) {
    --(ptr_->BaseControllBlock::share_count);
    ptr_->destroy();
    ptr_->deallocate();
  }
}
#pragma endregion

template <typename T, typename Alloc, typename... Args>
SharedPtr<T> AllocateShared(Alloc alloc, Args&&... args) {
  SharedPtr<T> shared;
  using Block = InPlaceControllBlock<T, Alloc>;
  typename Block::SelfAlloc block_alloc(alloc);
  auto tmp = Block::SelfAllocTraits::allocate(block_alloc, 1);
  Block::SelfAllocTraits::construct(block_alloc, tmp,
                                    std::forward<Args>(args)...);
  tmp->alloc = block_alloc;
  shared.ptr_ = tmp;
  return shared;
}

template <typename T, typename... Args>
SharedPtr<T> MakeShared(Args&&... args) {
  using Alloc = std::allocator<int>;
  return AllocateShared<T, Alloc, Args...>(Alloc(),
                                           std::forward<Args>(args)...);
}

template <typename T>
class WeakPtr {
 public:
  template <typename Y>
  friend class WeakPtr;

  WeakPtr() = default;
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  WeakPtr(const WeakPtr<Y>& other);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  WeakPtr(const SharedPtr<Y>& other);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  WeakPtr(WeakPtr<Y>&& other);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  WeakPtr<T>& operator=(const WeakPtr<Y>& other);
  template <typename Y>
    requires std::is_convertible_v<Y*, T*>
  WeakPtr<T>& operator=(WeakPtr<Y>&& other);
  ~WeakPtr() { un_weak(); }

  bool expired() { return (ptr_->BaseControllBlock::share_count == 0); }
  SharedPtr<T> lock();

 private:
  void un_weak();

  BaseControllBlock* ptr_ = nullptr;
};

#pragma region Weak
template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
WeakPtr<T>::WeakPtr(const WeakPtr<Y>& other) : ptr_(other.ptr_) {
  ptr_->BaseControllBlock::weak_count += 1;
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
WeakPtr<T>::WeakPtr(const SharedPtr<Y>& other) : ptr_(other.ptr_) {
  ptr_->BaseControllBlock::weak_count += 1;
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
WeakPtr<T>::WeakPtr(WeakPtr<Y>&& other) {
  *this = std::move(other);
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
WeakPtr<T>& WeakPtr<T>::operator=(const WeakPtr<Y>& other) {
  WeakPtr<T> copy(other);
  std::swap(ptr_, other.ptr_);
  return *this;
}

template <typename T>
template <typename Y>
  requires std::is_convertible_v<Y*, T*>
WeakPtr<T>& WeakPtr<T>::operator=(WeakPtr<Y>&& other) {
  un_weak();
  ptr_ = std::move(other.ptr_);
  other.ptr_ = nullptr;
  return *this;
}

template <typename T>
SharedPtr<T> WeakPtr<T>::lock() {
  SharedPtr<T> ptr;
  ptr->ptr_ = ptr_;
  return ptr;
}

template <typename T>
void WeakPtr<T>::un_weak() {
  if (ptr_ != nullptr) {
    --(ptr_->BaseControllBlock::weak_count);
    ptr_->deallocate();
  }
}
#pragma endregion

int main() {

}
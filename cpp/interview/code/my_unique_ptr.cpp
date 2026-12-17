#include <iostream>

template<typename T>
struct DefaultDeleter {
  void operator()(T* p) const noexcept {
    delete p;
  }
};

template <typename T, typename D = DefaultDeleter<T>>
class MyUniquePtr : private D {
public:
  explicit MyUniquePtr(T* data = nullptr, D d = D{}) noexcept: D(std::move(d)), data_(data) {}
  MyUniquePtr(const MyUniquePtr& o) = delete;
  MyUniquePtr& operator=(const MyUniquePtr& o) = delete;
  MyUniquePtr(MyUniquePtr&& o) noexcept : D(std::move(o.deleter())), data_(o.data_) { o.data_ = nullptr; }
  MyUniquePtr& operator=(MyUniquePtr&& o) noexcept
  {
    MyUniquePtr(std::move(o)).swap(*this);
    return *this;
  }
  ~MyUniquePtr() { if (data_) deleter()(data_); }

  T* get() const noexcept { return data_; }
  T* release() noexcept {
    T* tmp = data_;
    data_ = nullptr;
    return tmp; 
  }
  void reset(T* data = nullptr) noexcept {
    T* old = data_;
    data_ = data;
    if (old) deleter()(old);
  }
  T* operator->() const noexcept { return data_; }
  T& operator*() const noexcept { return *data_; }
  D& deleter() noexcept { return static_cast<D&>(*this); }
  const D& deleter() const noexcept { return static_cast<const D&>(*this); }
  explicit operator bool() const noexcept { return data_ != nullptr; }

  void swap(MyUniquePtr &o) noexcept {
    std::swap(o.data_, data_);
    std::swap(o.deleter(), deleter());
  }
private:
  T* data_;

};

struct Foo {
  Foo() { std::cout << "Foo ctor" << std::endl; }
  ~Foo() { std::cout << "Foo dtor" << std::endl; }
};

int main() {
  MyUniquePtr p(new Foo());
}

#include <iostream>
#include <atomic>

struct ControlBlock {
  ControlBlock() { std::cout << "ControlBlock" << std::endl; }
  ~ControlBlock() { std::cout << "~ControlBlock" << std::endl; }
  std::atomic<int> counter{0};
};

template <typename T>
class MySharedPtr {
public:
  explicit MySharedPtr(T* ptr) : ptr_(ptr)
  {
    try {
      cb_ = new ControlBlock();
    } catch (...) {
      delete ptr_;
      throw;
    }
    ++cb_->counter;
  }

  MySharedPtr(const MySharedPtr& o) : ptr_(o.ptr_), cb_(o.cb_)
  {
    if (cb_) {
      ++cb_->counter;
    }
  }

  MySharedPtr& operator=(const MySharedPtr& o)
  {
    MySharedPtr(o).swap(*this);
    return *this;
  }

  MySharedPtr(MySharedPtr&& o) noexcept : ptr_(o.ptr_), cb_(o.cb_)
  { o.ptr_ = nullptr; o.cb_ = nullptr; }
  MySharedPtr& operator=(MySharedPtr&& o) noexcept
  {
    MySharedPtr(std::move(o)).swap(*this);
    return *this;
  }
  ~MySharedPtr() { release(); }

  void swap(MySharedPtr& o) noexcept
  {
    std::swap(ptr_, o.ptr_);
    std::swap(cb_, o.cb_);
  }
  T* get() const noexcept { return ptr_; }
  T* operator->() const noexcept { return ptr_; }
  T& operator*() const noexcept { return *ptr_; }

  void reset(T* ptr) { MySharedPtr(ptr).swap(*this); }
  int use_count() const { return cb_ ? cb_->counter.load() : 0; }

private:
  T* ptr_;
  ControlBlock* cb_;

  void release()
  {
    if (!cb_) return;
    if (cb_->counter.fetch_sub(1, std::memory_order_acq_rel) == 1) {
      delete ptr_;
      delete cb_;
    }
  }
};

struct Foo {
  Foo() { std::cout << "Foo::ctor" << std::endl; }

  ~Foo() { std::cout << "Foo::dtor" << std::endl; }
};

int main()
{
  MySharedPtr s1(new Foo());
  std::cout << s1.use_count() << std::endl;
  MySharedPtr s2(s1);
  std::cout << s2.use_count() << std::endl;
  s2 = s1;
  std::cout << s1.use_count() << " " << s2.use_count() << std::endl;
}

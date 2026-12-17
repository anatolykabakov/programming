#include <iostream>

class Item {
public:
    Item& operator=(const Item& o) { 
        if (++count > 3) throw std::runtime_exception("bad copy");
        v = o.v;
        return *this;
    }

    static int count;
    static int throwAt;
};

int Item::count = 0;
int Item::throwAt = 3;

template<typename T>
class BadBuffer {
public:
    BadBuffer(int size): size_(size) {
        try {
            data_ = new T[size];
        } catch (...) {
            delete data_;
        }
    }
    BadBuffer& operator=(const Buffer& o) {

    }
    ~BadBuffer() {
        delete[] data_;
    }

private:
    T* data_;
    int size_{0};
};

int main() {
    BadBuffer<Item> a(2);
}
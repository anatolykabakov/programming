#include <iostream>
#include <functional>
#include <list>
#include <cassert>

template<typename Key, typename Value>
class MyUnorderedMap {
public:
    MyUnorderedMap(int size = 2) : 
        size_(size) {
        buckets_.resize(size);
    }
    void insert(const Key &key, const Value &value) {
        auto index = hashFunction(key);
        for (auto &item : buckets_[index]) {
            if (item.first == key) {
                item.second = value;
                return;
            }
        }
        buckets_[index].push_back({key, value});
        ++items_;
        
        if (items_ > size_) {
            std::cout << "rehash" << std::endl;
            rehash(size_ * 2);
        }
    }

    std::size_t size() const noexcept { return items_; }
    
    class Iterator {
    public:
        using BucketVector = std::vector<std::list<std::pair<Key, Value>>>;
        using ListIt = typename std::list<std::pair<Key, Value>>::iterator;
        
        Iterator(BucketVector* buckets, std::size_t idx, ListIt it): 
            buckets_(buckets), bucket_id_(idx), it_(it) {}
        Iterator(BucketVector* buckets, std::size_t idx): 
            buckets_(buckets),
            bucket_id_(idx) {
            while (bucket_id_ < buckets_->size() && (*buckets)[bucket_id_].empty()) {
                ++bucket_id_;
            }
            if (bucket_id_ < buckets_->size()) {
                it_ = (*buckets_)[bucket_id_].begin();
            }
        }
        Iterator& operator++() {
            ++it_;
            if (it_ == (*buckets_)[bucket_id_].end()) {
                ++bucket_id_;
                while (bucket_id_ < buckets_->size() && (*buckets_)[bucket_id_].empty()) {
                    ++bucket_id_;
                }
                if (bucket_id_ < buckets_->size()) {
                    it_ = (*buckets_)[bucket_id_].begin();
                }
            }
            return *this;
        }
        bool operator!=(const Iterator& o) const { 
            if (o.bucket_id_ == bucket_id_) {
                if (bucket_id_ >= buckets_->size()) {
                    return false;
                }
                return o.it_ != it_;
            }
            return o.bucket_id_ != bucket_id_;
        }
        bool operator==(const Iterator& o) const { return !(o.it_ != *this); }
        auto& operator*() { return *it_; }
        auto& operator->() { return it_; }

    private:
        BucketVector* buckets_;
        std::size_t bucket_id_;
        typename std::list<std::pair<Key, Value>>::iterator it_;
    };

    Iterator begin() { return Iterator{&buckets_, 0}; }
    Iterator end() { return Iterator{&buckets_, buckets_.size()}; }

    bool erase(const Key &k) {
        auto& chain = buckets_[hashFunction(k)];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (it->first == k) {
                it = chain.erase(it);
                --items_;
                return true;
            }
        }
        return false;
    }

    Iterator find(const Key &key) {
        auto bucket_id = hashFunction(key);
        auto& chain = buckets_[bucket_id];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (it->first == key) {
                return Iterator{&buckets_, bucket_id, it};
            }
        }
        return end();
    }
private:
    std::size_t size_{0};
    std::size_t items_{0};
    std::vector<std::list<std::pair<Key, Value>>> buckets_;
    
    std::size_t hashFunction(Key key) {
        std::hash<Key> hasher;
        return hasher(key) % size_;
    }
    
    void rehash(std::size_t new_size) {
        auto old_buckets = std::move(buckets_);
        size_ = new_size;
        buckets_.resize(new_size);
        
        for (const auto& b : old_buckets) {
            for (const auto& [key, value] : b) {
                std::size_t ind = hashFunction(key);
                buckets_[ind].push_back({key, value});
            }
        }
        
    }
};

void Insert_NewKey_FindAndReturnIt() {
    MyUnorderedMap<std::string, int> m;
    m.insert("one", 1);
   
    assert(m.size() == 1);
    auto it = m.find("one");
    assert(it != m.end());
    assert(it->first == "one");
    assert(it->second == 1);
}

void Find_MissingKey_ReturnEnd() {
    MyUnorderedMap<std::string, int> m;
    auto it = m.find("two");
    assert(it == m.end());
}


int main() {
    Insert_NewKey_FindAndReturnIt();
    Find_MissingKey_ReturnEnd();
}
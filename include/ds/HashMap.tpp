#ifndef RESTAURANT_DS_HASHMAP_TPP
#define RESTAURANT_DS_HASHMAP_TPP

template <typename K, typename V>
const double HashMap<K, V>::MAX_LOAD_FACTOR = 0.75;

template <typename K, typename V>
HashMap<K, V>::HashMap(std::size_t bucketCount)
    : buckets_(nullptr), bucketCount_(bucketCount == 0 ? 1 : bucketCount),
      count_(0), collisions_(0) {
    buckets_ = new Entry*[bucketCount_];
    for (std::size_t i = 0; i < bucketCount_; ++i) buckets_[i] = nullptr;
}

template <typename K, typename V>
std::size_t HashMap<K, V>::bucketFor(const K& key) const {
    return hashKey(key) % bucketCount_;
}

template <typename K, typename V>
void HashMap<K, V>::clear() {
    if (buckets_ == nullptr) return;
    for (std::size_t i = 0; i < bucketCount_; ++i) {
        Entry* cur = buckets_[i];
        while (cur != nullptr) {
            Entry* doomed = cur;
            cur = cur->next;
            delete doomed;
        }
        buckets_[i] = nullptr;
    }
    delete[] buckets_;
    buckets_ = nullptr;
    count_   = 0;
}

template <typename K, typename V>
void HashMap<K, V>::copyFrom(const HashMap& other) {
    bucketCount_ = other.bucketCount_;
    count_       = 0;
    collisions_  = 0;
    buckets_     = new Entry*[bucketCount_];
    for (std::size_t i = 0; i < bucketCount_; ++i) buckets_[i] = nullptr;
    other.forEach([this](const K& k, const V& v) { this->insert(k, v); });
}

template <typename K, typename V>
HashMap<K, V>::HashMap(const HashMap& other)
    : buckets_(nullptr), bucketCount_(0), count_(0), collisions_(0) {
    copyFrom(other);
}

template <typename K, typename V>
HashMap<K, V>& HashMap<K, V>::operator=(const HashMap& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

template <typename K, typename V>
HashMap<K, V>::~HashMap() { clear(); }

template <typename K, typename V>
void HashMap<K, V>::rehash(std::size_t newBucketCount) {
    Entry**     oldBuckets = buckets_;
    std::size_t oldCount   = bucketCount_;

    bucketCount_ = newBucketCount;
    buckets_     = new Entry*[bucketCount_];
    for (std::size_t i = 0; i < bucketCount_; ++i) buckets_[i] = nullptr;
    count_      = 0;
    collisions_ = 0;

    // Move the existing nodes rather than reallocating their payloads.
    for (std::size_t i = 0; i < oldCount; ++i) {
        Entry* cur = oldBuckets[i];
        while (cur != nullptr) {
            Entry* next = cur->next;
            std::size_t b = bucketFor(cur->key);
            if (buckets_[b] != nullptr) ++collisions_;
            cur->next  = buckets_[b];
            buckets_[b]= cur;
            ++count_;
            cur = next;
        }
    }
    delete[] oldBuckets;
}

template <typename K, typename V>
bool HashMap<K, V>::insert(const K& key, const V& value) {
    std::size_t b = bucketFor(key);
    for (Entry* cur = buckets_[b]; cur != nullptr; cur = cur->next) {
        if (cur->key == key) return false;        // duplicate key rejected
    }
    if (buckets_[b] != nullptr) ++collisions_;

    Entry* entry = new Entry(key, value);
    entry->next  = buckets_[b];
    buckets_[b]  = entry;
    ++count_;

    if (loadFactor() > MAX_LOAD_FACTOR) rehash(bucketCount_ * 2 + 1);
    return true;
}

template <typename K, typename V>
bool HashMap<K, V>::remove(const K& key) {
    std::size_t b    = bucketFor(key);
    Entry*      cur  = buckets_[b];
    Entry*      prev = nullptr;
    while (cur != nullptr) {
        if (cur->key == key) {
            if (prev == nullptr) buckets_[b] = cur->next;
            else                 prev->next  = cur->next;
            delete cur;
            --count_;
            return true;
        }
        prev = cur;
        cur  = cur->next;
    }
    return false;
}

template <typename K, typename V>
bool HashMap<K, V>::contains(const K& key) const {
    std::size_t b = bucketFor(key);
    for (Entry* cur = buckets_[b]; cur != nullptr; cur = cur->next) {
        if (cur->key == key) return true;
    }
    return false;
}

template <typename K, typename V>
V& HashMap<K, V>::at(const K& key) {
    std::size_t b = bucketFor(key);
    for (Entry* cur = buckets_[b]; cur != nullptr; cur = cur->next) {
        if (cur->key == key) return cur->value;
    }
    throw std::out_of_range("HashMap::at - key not found");
}

template <typename K, typename V>
const V& HashMap<K, V>::at(const K& key) const {
    std::size_t b = bucketFor(key);
    for (Entry* cur = buckets_[b]; cur != nullptr; cur = cur->next) {
        if (cur->key == key) return cur->value;
    }
    throw std::out_of_range("HashMap::at - key not found");
}

template <typename K, typename V>
std::size_t HashMap<K, V>::size() const        { return count_; }
template <typename K, typename V>
bool        HashMap<K, V>::isEmpty() const     { return count_ == 0; }
template <typename K, typename V>
std::size_t HashMap<K, V>::bucketCount() const { return bucketCount_; }
template <typename K, typename V>
std::size_t HashMap<K, V>::collisions() const  { return collisions_; }

template <typename K, typename V>
double HashMap<K, V>::loadFactor() const {
    return static_cast<double>(count_) / static_cast<double>(bucketCount_);
}

template <typename K, typename V>
std::size_t HashMap<K, V>::longestChain() const {
    std::size_t worst = 0;
    for (std::size_t i = 0; i < bucketCount_; ++i) {
        std::size_t len = 0;
        for (Entry* cur = buckets_[i]; cur != nullptr; cur = cur->next) ++len;
        if (len > worst) worst = len;
    }
    return worst;
}

template <typename K, typename V>
template <typename Visitor>
void HashMap<K, V>::forEach(Visitor visit) const {
    for (std::size_t i = 0; i < bucketCount_; ++i) {
        for (Entry* cur = buckets_[i]; cur != nullptr; cur = cur->next) {
            visit(cur->key, cur->value);
        }
    }
}

#endif // RESTAURANT_DS_HASHMAP_TPP

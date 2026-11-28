#ifndef RESTAURANT_DS_HASHMAP_H
#define RESTAURANT_DS_HASHMAP_H

#include <cstddef>
#include <stdexcept>
#include <string>

/*
 * HashMap<K, V> - hash table with separate chaining.
 *
 * Used for O(1) average lookup of an order by its ID. Separate chaining was
 * chosen over open addressing because deletion is simple and correct: a node
 * is unlinked from its bucket, with no tombstone bookkeeping.
 *
 * The table tracks collisions and load factor so the Performance submenu can
 * report real numbers instead of claiming O(1) and hoping.
 *
 * Owns heap nodes and a heap bucket array -> Rule of Three.
 */
template <typename K, typename V>
class HashMap {
private:
    struct Entry {
        K      key;
        V      value;
        Entry* next;                     // next entry in the same bucket
        Entry(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    Entry**     buckets_;
    std::size_t bucketCount_;
    std::size_t count_;                  // live key/value pairs
    std::size_t collisions_;             // inserts that landed on a used bucket

    static const std::size_t DEFAULT_BUCKETS = 101;  // prime: spreads keys better
    static const double      MAX_LOAD_FACTOR;        // rehash past this

    std::size_t bucketFor(const K& key) const;
    void        rehash(std::size_t newBucketCount);
    void        copyFrom(const HashMap& other);
    void        clear();

public:
    explicit HashMap(std::size_t bucketCount = DEFAULT_BUCKETS);
    HashMap(const HashMap& other);
    HashMap& operator=(const HashMap& other);
    ~HashMap();

    bool insert(const K& key, const V& value);   // false if key already present
    bool remove(const K& key);                   // false if key absent
    bool contains(const K& key) const;

    V&       at(const K& key);                   // throws if absent
    const V& at(const K& key) const;

    std::size_t size() const;
    bool        isEmpty() const;
    std::size_t bucketCount() const;
    std::size_t collisions() const;
    double      loadFactor() const;
    std::size_t longestChain() const;            // worst-case probe length

    template <typename Visitor>
    void forEach(Visitor visit) const;           // visit(key, value)
};

// Hash helpers. Specialised for the key types this project actually uses so
// the table does not depend on std::hash.
inline std::size_t hashKey(int key)                { return static_cast<std::size_t>(key < 0 ? -key : key); }
inline std::size_t hashKey(std::size_t key)        { return key; }
inline std::size_t hashKey(const std::string& key) {
    std::size_t h = 5381;                        // djb2
    for (std::size_t i = 0; i < key.size(); ++i) {
        h = ((h << 5) + h) + static_cast<unsigned char>(key[i]);
    }
    return h;
}

#include "HashMap.tpp"
#endif // RESTAURANT_DS_HASHMAP_H

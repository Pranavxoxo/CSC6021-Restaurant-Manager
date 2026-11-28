#ifndef RESTAURANT_DS_ARRAYLIST_H
#define RESTAURANT_DS_ARRAYLIST_H

#include <cstddef>
#include <stdexcept>

/*
 * ArrayList<T> - growable dynamic array.
 *
 * Holds the line items inside an Order and backs the report tables, where
 * contiguous storage and index access matter more than cheap insertion in the
 * middle. Growth doubles the capacity, so appending is amortised O(1).
 *
 * sort() is a merge sort: O(n log n) worst case and stable, which keeps equal
 * keys in insertion order when a report sorts on a non-unique field.
 *
 * Owns a heap array -> Rule of Three.
 */
template <typename T>
class ArrayList {
private:
    T*          items_;
    std::size_t count_;
    std::size_t capacity_;

    void grow(std::size_t minimum);
    void mergeSortRange(T* scratch, std::size_t lo, std::size_t hi,
                        bool (*before)(const T&, const T&));

public:
    explicit ArrayList(std::size_t initialCapacity = 8);
    ArrayList(const ArrayList& other);
    ArrayList& operator=(const ArrayList& other);
    ~ArrayList();

    void add(const T& value);
    bool removeAt(std::size_t index);
    void clear();

    T&       operator[](std::size_t index);          // overloaded subscript
    const T& operator[](std::size_t index) const;
    T&       at(std::size_t index);
    const T& at(std::size_t index) const;

    std::size_t size() const;
    bool        isEmpty() const;

    // Comparator is a plain function pointer so the header stays dependency free.
    void sort(bool (*before)(const T&, const T&));

    template <typename Visitor>
    void forEach(Visitor visit) const;
};

#include "ArrayList.tpp"
#endif // RESTAURANT_DS_ARRAYLIST_H

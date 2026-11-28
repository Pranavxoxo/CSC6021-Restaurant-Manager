#ifndef RESTAURANT_DS_ARRAYLIST_TPP
#define RESTAURANT_DS_ARRAYLIST_TPP

template <typename T>
ArrayList<T>::ArrayList(std::size_t initialCapacity)
    : items_(nullptr), count_(0),
      capacity_(initialCapacity == 0 ? 1 : initialCapacity) {
    items_ = new T[capacity_];
}

template <typename T>
ArrayList<T>::ArrayList(const ArrayList& other)
    : items_(new T[other.capacity_]), count_(other.count_),
      capacity_(other.capacity_) {
    for (std::size_t i = 0; i < count_; ++i) items_[i] = other.items_[i];
}

template <typename T>
ArrayList<T>& ArrayList<T>::operator=(const ArrayList& other) {
    if (this != &other) {
        delete[] items_;
        capacity_ = other.capacity_;
        count_    = other.count_;
        items_    = new T[capacity_];
        for (std::size_t i = 0; i < count_; ++i) items_[i] = other.items_[i];
    }
    return *this;
}

template <typename T>
ArrayList<T>::~ArrayList() { delete[] items_; }

template <typename T>
void ArrayList<T>::grow(std::size_t minimum) {
    std::size_t newCapacity = capacity_ * 2;
    if (newCapacity < minimum) newCapacity = minimum;
    T* bigger = new T[newCapacity];
    for (std::size_t i = 0; i < count_; ++i) bigger[i] = items_[i];
    delete[] items_;
    items_    = bigger;
    capacity_ = newCapacity;
}

template <typename T>
void ArrayList<T>::add(const T& value) {
    if (count_ == capacity_) grow(count_ + 1);
    items_[count_++] = value;
}

template <typename T>
bool ArrayList<T>::removeAt(std::size_t index) {
    if (index >= count_) return false;
    for (std::size_t i = index; i + 1 < count_; ++i) items_[i] = items_[i + 1];
    --count_;
    return true;
}

template <typename T>
void ArrayList<T>::clear() { count_ = 0; }

template <typename T>
T& ArrayList<T>::operator[](std::size_t index) { return items_[index]; }

template <typename T>
const T& ArrayList<T>::operator[](std::size_t index) const { return items_[index]; }

template <typename T>
T& ArrayList<T>::at(std::size_t index) {
    if (index >= count_) throw std::out_of_range("ArrayList::at - index out of range");
    return items_[index];
}

template <typename T>
const T& ArrayList<T>::at(std::size_t index) const {
    if (index >= count_) throw std::out_of_range("ArrayList::at - index out of range");
    return items_[index];
}

template <typename T>
std::size_t ArrayList<T>::size() const { return count_; }

template <typename T>
bool ArrayList<T>::isEmpty() const { return count_ == 0; }

template <typename T>
void ArrayList<T>::mergeSortRange(T* scratch, std::size_t lo, std::size_t hi,
                                  bool (*before)(const T&, const T&)) {
    if (hi - lo < 2) return;
    std::size_t mid = lo + (hi - lo) / 2;
    mergeSortRange(scratch, lo, mid, before);
    mergeSortRange(scratch, mid, hi, before);

    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        // "not before" keeps the left run first on ties -> stable sort
        if (before(items_[j], items_[i])) scratch[k++] = items_[j++];
        else                              scratch[k++] = items_[i++];
    }
    while (i < mid) scratch[k++] = items_[i++];
    while (j < hi)  scratch[k++] = items_[j++];
    for (std::size_t x = lo; x < hi; ++x) items_[x] = scratch[x];
}

template <typename T>
void ArrayList<T>::sort(bool (*before)(const T&, const T&)) {
    if (count_ < 2) return;
    T* scratch = new T[count_];
    mergeSortRange(scratch, 0, count_, before);
    delete[] scratch;
}

template <typename T>
template <typename Visitor>
void ArrayList<T>::forEach(Visitor visit) const {
    for (std::size_t i = 0; i < count_; ++i) visit(items_[i]);
}

#endif // RESTAURANT_DS_ARRAYLIST_TPP

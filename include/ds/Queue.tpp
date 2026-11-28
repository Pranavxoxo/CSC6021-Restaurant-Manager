#ifndef RESTAURANT_DS_QUEUE_TPP
#define RESTAURANT_DS_QUEUE_TPP

template <typename T>
Queue<T>::Queue() : front_(nullptr), back_(nullptr), count_(0) {}

template <typename T>
void Queue<T>::copyFrom(const Queue& other) {
    front_ = back_ = nullptr;
    count_ = 0;
    for (Node* cur = other.front_; cur != nullptr; cur = cur->next) {
        enqueue(cur->data);          // re-link fresh nodes: deep, not shallow
    }
}

template <typename T>
Queue<T>::Queue(const Queue& other) { copyFrom(other); }

template <typename T>
Queue<T>& Queue<T>::operator=(const Queue& other) {
    if (this != &other) {            // self-assignment guard
        clear();
        copyFrom(other);
    }
    return *this;
}

template <typename T>
void Queue<T>::clear() {
    while (front_ != nullptr) {
        Node* doomed = front_;
        front_ = front_->next;
        delete doomed;
    }
    back_  = nullptr;
    count_ = 0;
}

template <typename T>
Queue<T>::~Queue() { clear(); }

template <typename T>
void Queue<T>::enqueue(const T& value) {
    Node* node = new Node(value);
    if (back_ == nullptr) {          // empty queue: node is both ends
        front_ = back_ = node;
    } else {
        back_->next = node;
        back_       = node;
    }
    ++count_;
}

template <typename T>
T Queue<T>::dequeue() {
    if (front_ == nullptr) {
        throw std::underflow_error("Queue::dequeue - the queue is empty");
    }
    Node* doomed = front_;
    T     value  = doomed->data;     // copy out before the node dies
    front_ = front_->next;
    if (front_ == nullptr) back_ = nullptr;
    delete doomed;
    --count_;
    return value;
}

template <typename T>
const T& Queue<T>::peek() const {
    if (front_ == nullptr) {
        throw std::underflow_error("Queue::peek - the queue is empty");
    }
    return front_->data;
}

template <typename T>
bool Queue<T>::isEmpty() const { return count_ == 0; }

template <typename T>
std::size_t Queue<T>::size() const { return count_; }

template <typename T>
template <typename Visitor>
void Queue<T>::forEach(Visitor visit) const {
    for (Node* cur = front_; cur != nullptr; cur = cur->next) visit(cur->data);
}

#endif // RESTAURANT_DS_QUEUE_TPP

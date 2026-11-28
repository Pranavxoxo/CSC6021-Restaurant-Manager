#ifndef RESTAURANT_DS_STACK_TPP
#define RESTAURANT_DS_STACK_TPP

template <typename T>
Stack<T>::Stack() : top_(nullptr), count_(0) {}

template <typename T>
void Stack<T>::copyFrom(const Stack& other) {
    top_   = nullptr;
    count_ = 0;
    if (other.top_ == nullptr) return;

    // Copy the top node first, then walk down, appending below each time, so
    // the copy preserves order instead of reversing it.
    top_        = new Node(other.top_->data);
    Node* mine  = top_;
    Node* theirs= other.top_->below;
    while (theirs != nullptr) {
        mine->below = new Node(theirs->data);
        mine        = mine->below;
        theirs      = theirs->below;
    }
    count_ = other.count_;
}

template <typename T>
Stack<T>::Stack(const Stack& other) { copyFrom(other); }

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

template <typename T>
void Stack<T>::clear() {
    while (top_ != nullptr) {
        Node* doomed = top_;
        top_ = top_->below;
        delete doomed;
    }
    count_ = 0;
}

template <typename T>
Stack<T>::~Stack() { clear(); }

template <typename T>
void Stack<T>::push(const T& value) {
    Node* node = new Node(value);
    node->below = top_;
    top_        = node;
    ++count_;
}

template <typename T>
T Stack<T>::pop() {
    if (top_ == nullptr) {
        throw std::underflow_error("Stack::pop - the stack is empty");
    }
    Node* doomed = top_;
    T     value  = doomed->data;
    top_ = top_->below;
    delete doomed;
    --count_;
    return value;
}

template <typename T>
const T& Stack<T>::peek() const {
    if (top_ == nullptr) {
        throw std::underflow_error("Stack::peek - the stack is empty");
    }
    return top_->data;
}

template <typename T>
bool Stack<T>::isEmpty() const { return count_ == 0; }

template <typename T>
std::size_t Stack<T>::size() const { return count_; }

template <typename T>
template <typename Visitor>
void Stack<T>::forEach(Visitor visit) const {
    for (Node* cur = top_; cur != nullptr; cur = cur->below) visit(cur->data);
}

#endif // RESTAURANT_DS_STACK_TPP

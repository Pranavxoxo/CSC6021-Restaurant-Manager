#ifndef RESTAURANT_DS_STACK_H
#define RESTAURANT_DS_STACK_H

#include <cstddef>
#include <stdexcept>

/*
 * Stack<T> - singly linked LIFO stack.
 *
 * Used for completed-order history and for the undo feature: the most recent
 * action must be the first one reversed, which is exactly LIFO. Linked rather
 * than array-based so history is not capped at a fixed size.
 *
 * Owns heap nodes -> Rule of Three.
 */
template <typename T>
class Stack {
private:
    struct Node {
        T     data;
        Node* below;                      // the element pushed before this one
        explicit Node(const T& value) : data(value), below(nullptr) {}
    };

    Node*       top_;
    std::size_t count_;

    void copyFrom(const Stack& other);
    void clear();

public:
    Stack();
    Stack(const Stack& other);
    Stack& operator=(const Stack& other);
    ~Stack();

    void push(const T& value);            // O(1)
    T    pop();                           // O(1)
    const T& peek() const;

    bool        isEmpty() const;
    std::size_t size() const;

    // Walks top -> bottom, i.e. newest first, which is the order history
    // reports should print in.
    template <typename Visitor>
    void forEach(Visitor visit) const;
};

#include "Stack.tpp"
#endif // RESTAURANT_DS_STACK_H

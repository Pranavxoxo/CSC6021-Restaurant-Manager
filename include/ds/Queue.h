#ifndef RESTAURANT_DS_QUEUE_H
#define RESTAURANT_DS_QUEUE_H

#include <cstddef>
#include <stdexcept>

/*
 * Queue<T> - singly linked FIFO queue.
 *
 * Used in this project for the kitchen ticket line: tickets are cooked in the
 * order they arrive. A linked queue is used rather than a fixed array so the
 * line can never report a false overflow, and enqueue/dequeue stay O(1).
 *
 * Owns raw heap nodes, so it implements the Rule of Three:
 * destructor, copy constructor, copy-assignment operator.
 */
template <typename T>
class Queue {
private:
    struct Node {
        T      data;
        Node*  next;
        explicit Node(const T& value) : data(value), next(nullptr) {}
    };

    Node*       front_;   // next item to leave
    Node*       back_;    // most recent arrival
    std::size_t count_;   // live elements; removes front==back ambiguity

    void copyFrom(const Queue& other);   // deep copy helper
    void clear();                        // release every node

public:
    Queue();                             // default constructor
    Queue(const Queue& other);           // copy constructor (deep copy)
    Queue& operator=(const Queue& other);// copy assignment (deep copy)
    ~Queue();                            // destructor

    void enqueue(const T& value);        // add at back,  O(1)
    T    dequeue();                      // remove front, O(1)
    const T& peek() const;               // read front without removing

    bool        isEmpty() const;
    std::size_t size() const;

    // Read-only traversal for reports. The visitor is any callable taking
    // (const T&); this keeps reporting logic out of the container.
    template <typename Visitor>
    void forEach(Visitor visit) const;
};

#include "Queue.tpp"
#endif // RESTAURANT_DS_QUEUE_H

#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>

class Queue {
public:
    Queue();
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    Queue(Queue&& other) noexcept;
    Queue& operator=(Queue&& other) noexcept;

    bool enqueue(int value);
    bool dequeue(int& outValue);
    bool peek(int& outValue) const;
    bool isEmpty() const;
    std::size_t size() const;
    void clear();

private:
    struct Node {
        int data;
        Node* next;

        explicit Node(int value, Node* nextNode = nullptr)
            : data(value), next(nextNode) {}
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

#endif  // QUEUE_H

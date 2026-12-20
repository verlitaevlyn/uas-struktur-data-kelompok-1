#include "queue.h"

#include <new>

Queue::Queue() = default;

Queue::~Queue() {
    clear();
}

Queue::Queue(Queue&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

Queue& Queue::operator=(Queue&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;

        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

bool Queue::enqueue(int value) {
    Node* newNode = new (std::nothrow) Node(value, nullptr);
    if (newNode == nullptr) {
        return false;
    }

    if (isEmpty()) {
        head_ = newNode;
        tail_ = newNode;
    } else {
        tail_->next = newNode;
        tail_ = newNode;
    }

    ++size_;
    return true;
}

bool Queue::dequeue(int& outValue) {
    if (isEmpty()) {
        return false;
    }

    Node* oldHead = head_;
    outValue = oldHead->data;
    head_ = head_->next;
    delete oldHead;
    --size_;

    if (head_ == nullptr) {
        tail_ = nullptr;
    }

    return true;
}

bool Queue::peek(int& outValue) const {
    if (isEmpty()) {
        return false;
    }

    outValue = head_->data;
    return true;
}

bool Queue::isEmpty() const {
    return head_ == nullptr;
}

std::size_t Queue::size() const {
    return size_;
}

void Queue::clear() {
    int discarded = 0;
    while (dequeue(discarded)) {
    }
}

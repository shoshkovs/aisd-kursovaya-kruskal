#ifndef QUEUE_H
#define QUEUE_H

#include "DynamicArray.h"

// элементы не удаляются, голова очереди просто сдвигается вперёд
template <typename T>
class Queue {
    DynamicArray<T> items_;
    int head_;

public:
    Queue() : head_(0) {}

    void push(const T& value) {
        items_.pushBack(value);
    }

    T pop() {
        T value = items_[head_];
        head_++;
        return value;
    }

    bool empty() const {
        return head_ == items_.size();
    }
};

#endif

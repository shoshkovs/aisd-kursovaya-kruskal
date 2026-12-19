#ifndef STACK_H
#define STACK_H

#include "DynamicArray.h"

template <typename T>
class Stack {
    DynamicArray<T> items_;

public:
    void push(const T& value) {
        items_.pushBack(value);
    }

    T pop() {
        T value = items_.back();
        items_.popBack();
        return value;
    }

    bool empty() const {
        return items_.empty();
    }
};

#endif

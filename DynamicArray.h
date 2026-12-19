#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstdlib>
#include <iostream>

template <typename T>
class DynamicArray {
    T* data_;
    int size_;
    int capacity_;

    void copyFrom(const DynamicArray& other) {
        size_ = other.size_;
        capacity_ = other.capacity_;
        data_ = nullptr;
        if (capacity_ > 0) {
            data_ = new T[capacity_];
        }
        for (int i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    }

    void grow() {
        int newCapacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        T* newData = new T[newCapacity];
        for (int i = 0; i < size_; i++) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    void checkIndex(int index) const {
        if (index < 0 || index >= size_) {
            std::cerr << "Error: array index out of range" << std::endl;
            std::exit(1);
        }
    }

public:
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

    DynamicArray(int count, const T& value) : data_(nullptr), size_(0), capacity_(0) {
        for (int i = 0; i < count; i++) {
            pushBack(value);
        }
    }

    DynamicArray(const DynamicArray& other) {
        copyFrom(other);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data_;
            copyFrom(other);
        }
        return *this;
    }

    ~DynamicArray() {
        delete[] data_;
    }

    void pushBack(const T& value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_] = value;
        size_++;
    }

    void popBack() {
        if (size_ == 0) {
            std::cerr << "Error: popBack from empty array" << std::endl;
            std::exit(1);
        }
        size_--;
    }

    T& operator[](int index) {
        checkIndex(index);
        return data_[index];
    }

    const T& operator[](int index) const {
        checkIndex(index);
        return data_[index];
    }

    T& back() {
        checkIndex(size_ - 1);
        return data_[size_ - 1];
    }

    int size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }
};

#endif

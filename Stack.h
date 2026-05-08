#pragma once
#include <cstddef>
#include <stdexcept>
#include "DynamicArray.h"

template <typename T>
class Stack {
private:
    DynamicArray<T> arr_;
    std::size_t size_;

    void grow() {
        if (size_ == arr_.capacity()) {
            arr_.resize(arr_.capacity() * 2);
        }
    }

public:
    explicit Stack(std::size_t cap = 2) : arr_(cap), size_(0) {}

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return arr_.capacity(); }

    void push(const T& value) {
        grow();
        arr_[size_++] = value;
    }

    T pop() {
        if (empty()) {
            throw std::underflow_error("Cannot pop from empty stack.");
        }
        --size_;
        return std::move(arr_[size_]);
    }

    T& top() {
        if (empty()) {
            throw std::underflow_error("Cannot read top of empty stack.");
        }
        return arr_[size_ - 1];
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("Cannot read top of empty stack.");
        }
        return arr_[size_ - 1];
    }
};

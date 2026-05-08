#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class DynamicArray {
private:
    T* data_;
    std::size_t cap_;

public:
    explicit DynamicArray(std::size_t cap = 2) : data_(nullptr), cap_(cap) {
        if (cap_ == 0) {
            throw std::invalid_argument("Initial capacity must be greater than 0.");
        }
        data_ = new T[cap_];
    }

    ~DynamicArray() {
        delete[] data_;
    }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    std::size_t capacity() const {
        return cap_;
    }

    T& operator[](std::size_t i) {
        if (i >= cap_) {
            throw std::out_of_range("Index out of range.");
        }
        return data_[i];
    }

    const T& operator[](std::size_t i) const {
        if (i >= cap_) {
            throw std::out_of_range("Index out of range.");
        }
        return data_[i];
    }

    void resize(std::size_t newCap) {
        if (newCap == 0) {
            throw std::invalid_argument("New capacity must be greater than 0.");
        }
        if (newCap <= cap_) {
            return;
        }

        T* newData = new T[newCap];
        for (std::size_t i = 0; i < cap_; ++i) {
            newData[i] = std::move(data_[i]);
        }

        delete[] data_;
        data_ = newData;
        cap_ = newCap;
    }
};

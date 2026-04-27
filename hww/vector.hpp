#pragma once

#include <cstddef>   // for size_t
#include <stdexcept> // for std::out_of_range
#include <concepts>  // for std::convertible_to
#include <utility>   // for std::move

// C++20 concept: T must support == and the result must be bool-like
template <typename T>
concept EqualityComparable = requires(const T& a, const T& b) {
    { a == b } -> std::convertible_to<bool>;
};

template <EqualityComparable T>
class Vector {
private:
    T*     data_;
    size_t size_;
    size_t capacity_;

    // Allocate raw buffer, copy-construct elements, destroy old ones.
    // This avoids requiring T to have a default constructor.
    void resize_capacity(size_t new_capacity) {
        T* new_data = static_cast<T*>(::operator new(new_capacity * sizeof(T)));
        for (size_t i = 0; i < size_; ++i) {
            new (new_data + i) T(data_[i]);  // placement-new copy-construct
        }
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();                   // explicitly destroy old elements
        }
        ::operator delete(data_);            // free old raw buffer
        data_     = new_data;
        capacity_ = new_capacity;
    }

public:
    // -----------------------------------------------------------------------
    // Nested Iterator (non-const)
    // -----------------------------------------------------------------------
    class Iterator {
    private:
        T* current_;

    public:
        Iterator(T* ptr) : current_(ptr) {}

        // Dereference: return reference to current element
        T& operator*() {
            return *current_;
        }

        // Pre-increment: advance and return self
        Iterator& operator++() {
            ++current_;
            return *this;
        }

        // Inequality: iterators differ when they point to different locations
        bool operator!=(const Iterator& other) const {
            return current_ != other.current_;
        }
    };

    // -----------------------------------------------------------------------
    // Nested ConstIterator
    // -----------------------------------------------------------------------
    class ConstIterator {
    private:
        const T* current_;

    public:
        ConstIterator(const T* ptr) : current_(ptr) {}

        // Dereference: return const reference to current element
        const T& operator*() const {
            return *current_;
        }

        // Pre-increment: advance and return self
        ConstIterator& operator++() {
            ++current_;
            return *this;
        }

        // Inequality: iterators differ when they point to different locations
        bool operator!=(const ConstIterator& other) const {
            return current_ != other.current_;
        }
    };

    // -----------------------------------------------------------------------
    // Constructor / Destructor
    // -----------------------------------------------------------------------

    // Start with null data, zero size and capacity
    Vector() : data_(nullptr), size_(0), capacity_(0) {}

    // Destroy all live elements, then free raw buffer
    ~Vector() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        ::operator delete(data_);
    }

    // Disable copying (copy constructor and copy assignment)
    Vector(const Vector&)            = delete;
    Vector& operator=(const Vector&) = delete;

    // -----------------------------------------------------------------------
    // Capacity / size queries
    // -----------------------------------------------------------------------

    size_t size()     const { return size_; }
    size_t capacity() const { return capacity_; }
    bool   empty()    const { return size_ == 0; }

    // -----------------------------------------------------------------------
    // Modifiers
    // -----------------------------------------------------------------------

    // Append a value; grow array by 2x (or start at 1) when full
    void push_back(const T& value) {
        if (size_ == capacity_) {
            size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
            resize_capacity(new_cap);
        }
        new (data_ + size_) T(value);  // placement-new construct
        ++size_;
    }

    // -----------------------------------------------------------------------
    // Element access
    // -----------------------------------------------------------------------

    // Bounds-checked access; throws std::out_of_range on bad index
    T& at(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Vector::at() — index out of range");
        }
        return data_[index];
    }

    // Const overload of at()
    const T& at(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Vector::at() — index out of range");
        }
        return data_[index];
    }

    // Unchecked bracket access (non-const)
    T& operator[](size_t index) {
        return data_[index];
    }

    // Unchecked bracket access (const)
    const T& operator[](size_t index) const {
        return data_[index];
    }

    // -----------------------------------------------------------------------
    // Equality
    // -----------------------------------------------------------------------

    // Two vectors are equal iff they have the same size and matching elements
    bool operator==(const Vector<T>& other) const {
        if (size_ != other.size_) {
            return false;
        }
        for (size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) {
                return false;
            }
        }
        return true;
    }

    // -----------------------------------------------------------------------
    // Iterators
    // -----------------------------------------------------------------------

    // Non-const begin/end
    Iterator begin() { return Iterator(data_); }
    Iterator end()   { return Iterator(data_ + size_); }

    // Const begin/end (used when the Vector itself is const)
    ConstIterator begin() const { return ConstIterator(data_); }
    ConstIterator end()   const { return ConstIterator(data_ + size_); }
};
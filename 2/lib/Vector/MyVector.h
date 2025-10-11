//
// Created by kairos on 10/11/25.
//

#ifndef LAB2_MYVECTOR_H
#define LAB2_MYVECTOR_H
#include <algorithm>
#include <stdexcept>


template<typename T> class MyVector {
private:
    T* data;
    size_t _size;
    size_t _capacity;

    void allocate(const size_t new_capacity) {
        if (new_capacity == 0) {
            data = nullptr;
            _capacity = 0;
            return;
        }
        data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));
        _capacity = new_capacity;
    }

    void deallocate() {
        if (data != nullptr) {
            for (size_t i = 0; i < _size; i++) {
                data[i].~T();
            }
            operator delete[](data);
            data = nullptr;
        }
        _size = 0;
        _capacity = 0;
    }

    void grow() {
        const size_t new_capacity = _capacity == 0 ? 1 : _capacity * 2;
        reserve(new_capacity);
    }

    void shrink() {
        const size_t new_capacity = _size;
        T* new_data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));

        for (size_t i = 0; i < _size; i++) {
            new (&new_data[i]) T(std::move_if_noexcept(data[i]));
            data[i].~T();
        }

        operator delete[](data);
        data = new_data;
        _capacity = new_capacity;
    }

public:
    MyVector(): data(nullptr), _size(0), _capacity(0) {}

    explicit MyVector(const size_t capacity) : data(nullptr), _size(0), _capacity(capacity) {
        allocate(capacity);
    }


    MyVector(const MyVector& other) {
        allocate(other._capacity);
        _size = other._size;
        _capacity = other._capacity;
        for (size_t i = 0; i < _size; i++) {
            new (&data[i]) T(other.data[i]);
        }
    }

    MyVector(MyVector&& other) noexcept:
        data(other.data), _size(other._size), _capacity(other._capacity) {
        other.data = nullptr;
        other._size = 0;
        other._capacity = 0;
    }
    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            MyVector temp(other);
            swap(*this, temp);
        }
        return *this;
    }

    MyVector& operator=(MyVector&& other) noexcept {
        if (this != &other) {
            deallocate();
            data = other.data;
            _size = other._size;
            _capacity = other._capacity;
            other._size = 0;
            other._capacity = 0;
            other.data = nullptr;
        }
        return *this;
    }

    ~MyVector() {
        deallocate();
    }

    void reserve(const size_t new_capacity) {
        if (new_capacity < _capacity) {
            throw std::invalid_argument("reserve cannot be used to decrease space");
        }
        T* new_data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));

        for (size_t i = 0; i < _size; i++) {
            new (&new_data[i]) T(std::move_if_noexcept(data[i]));
            data[i].~T();
        }

        operator delete[](data);
        data = new_data;
        _capacity = new_capacity;
    }

    void push_back(const T& value) {
        if (_size == _capacity) {
            grow();
        }
        new (&data[_size++]) T(value);
    }

    void push_back(T&& value) {
        if (_size == _capacity) {
            grow();
        }
        new (&data[_size++]) T(std::move(value));
    }

    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }

    const T& at(size_t index) const {
        if (index >= _size)
            throw std::out_of_range("index out of range");
        return data[index];
    }

    T& at(size_t index) {
        if (index >= _size)
            throw std::out_of_range("index out of range");
        return data[index];
    }

    size_t size() const { return _size; }
    size_t capacity() const { return _capacity; }
    bool empty() const { return _size == 0; }

    void pop_back() {
        if (_size <= 0) {
            throw std::out_of_range("size out of range");
        }
        data[_size--].~T();
    }

    void clear() {
        deallocate();
    }

    friend void swap(MyVector& first, MyVector& second) noexcept {
        using std::swap;
        swap(first._size, second._size);
        swap(first._capacity, second._capacity);
        swap(first.data, second.data);
    }

    T* begin() { return &data[0]; }
    T* end() { return &data[_size]; }

    const T* begin() const { return &data[0]; }
    const T* end() const { return &data[_size]; }

    T* erase(T* pos) {
        if (pos < data || pos >= end()) {
            throw std::out_of_range("iterator out of range");
        }

        pos->~T();

        for (T* it = pos; it < end() - 1; ++it) {
            new (it) T(std::move_if_noexcept(*(it+1)));
            (it + 1)->~T();
        }

        --_size;
        return pos;
    }

    T* erase(T* first, T* last) {
        if (first > last || first < data || last > end()) {
            throw std::out_of_range("iterator out of range");
        }

        if (first == last) {
            return first;
        }

        size_t n = std::distance(first, last);

        for (T* it = first; it < last; ++it) {
            it->~T();
        }

        T* src = last;
        T* dst = first;
        while (src != data + _size) {
            new (dst) T(std::move_if_noexcept(*src));
            src->~T();
            ++dst;
            ++src;
        }

        _size -= n;
        return first;
    }


};



#endif //LAB2_MYVECTOR_H
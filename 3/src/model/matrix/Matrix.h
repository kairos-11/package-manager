//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_MATRIX_H
#define INC_3_MATRIX_H

#include <cstddef>
#include <vector>

template <typename T>
class Matrix {
    size_t width;
    size_t height;
    std::vector<T> data;

public:
    Matrix(const size_t width, const size_t height) : width(width), height(height), data(width * height) {}

    T* operator[](const size_t row) {
        return &data[row * width];
    }

    const T* operator[](const size_t row) const {
        return &data[row * width];
    }

    [[nodiscard]] size_t get_width() const { return width; }
    [[nodiscard]] size_t get_height() const { return height; }

};

#endif //INC_3_MATRIX_H
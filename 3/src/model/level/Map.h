//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_MAP_H
#define INC_3_MAP_H

#include "Cell.h"
#include "../matrix/Matrix.h"

class Map {
private:
    Matrix<Cell> grid;

public:
    Map(size_t width, size_t height);

    [[nodiscard]] size_t get_width() const;
    [[nodiscard]] size_t get_height() const;
    [[nodiscard]] Matrix<Cell>& get_grid() const;

    [[nodiscard]] Cell& at(size_t row, size_t col);
    [[nodiscard]] const Cell& at(size_t row, size_t col) const;

    Map& set_size(size_t width, size_t height);
};


#endif //INC_3_MAP_H
//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_POSITIONSERVICE_H
#define INC_3_POSITIONSERVICE_H

#include "../repository/level/Level.h"

class PositionService {
public:
    bool is_visible(Level& level, size_t x, size_t y) const;

    std::vector<Entity&> get_entities_at(Level& level, size_t x, size_t y) const;

    double get_distance(Level& level, size_t x1, size_t y1, size_t x2, size_t y2) const;

    bool is_free(Level& level, size_t x, size_t y) const;

};

#endif //INC_3_POSITIONSERVICE_H
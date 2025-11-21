//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_PATHSERVICE_H
#define INC_3_PATHSERVICE_H

#include "../repository/level/Level.h"

class PathService {
public:
    std::vector<Entity&> make_path(Level& level, uint32_t id, size_t x, size_t y) const;
};

#endif //INC_3_PATHSERVICE_H
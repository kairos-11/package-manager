//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MOVESYSTEM_H
#define INC_3_MOVESYSTEM_H

#include "../../repository/level/Level.h"

class MoveSystem {
public:
    bool update(Level& level); // returns if move was successful. need to check for move mark
};

#endif //INC_3_MOVESYSTEM_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MOVESYSTEM_H
#define INC_3_MOVESYSTEM_H

#include "../../repository/level/Level.h"
#include "../components/MoveMark.h"

class MoveSystem {
public:
    // returns if move was successful. need to check for move mark
    bool update(Level& level){
        auto movers = level.query<MoveMark>();
        for (auto& mover : movers){
            
        }
    }

};

#endif //INC_3_MOVESYSTEM_H
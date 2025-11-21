//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MELEESYSTEM_H
#define INC_3_MELEESYSTEM_H

#include "../../repository/level/Level.h"

class AttackSystem {
public:
    double update(Level& level); // returns damage given. need to check inside if melee attack or shoot attack with specific component
    // also check if target is Tile or Character.
};

#endif //INC_3_MELEESYSTEM_H
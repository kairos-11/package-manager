//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_RELOADSYSTEM_H
#define INC_3_RELOADSYSTEM_H

#include "../../repository/level/Level.h"

class ReloadSystem {
public:
    double update(Level& level); // returns if reload successful. ex: no ammo in inventory
};

#endif //INC_3_RELOADSYSTEM_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_OCCUPIEDTILE_H
#define INC_3_OCCUPIEDTILE_H
#include "Component.h"
#include "../Entity.h"

class OccupiedTile : public Component {
public:
    std::shared_ptr<Entity> character;
};

#endif //INC_3_OCCUPIEDTILE_H
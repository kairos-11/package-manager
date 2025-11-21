//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_CONTAINERTILE_H
#define INC_3_CONTAINERTILE_H
#include "Component.h"
#include "../Entity.h"

class ContainerTile : public Component {
public:
    std::vector<std::shared_ptr<Entity>> items;
};

#endif //INC_3_CONTAINERTILE_H
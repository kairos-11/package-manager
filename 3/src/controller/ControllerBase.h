//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_CONTROLLERBASE_H
#define INC_3_CONTROLLERBASE_H
#include "../model/entities/Entity.h"

class ControllerBase {
public:
    virtual ~ControllerBase() = default;

    virtual void update() = 0;

    virtual void set_controlled_entity(std::shared_ptr<Entity>) = 0;
};

#endif //INC_3_CONTROLLERBASE_H
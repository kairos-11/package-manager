//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_CARRYING_H
#define INC_3_CARRYING_H
#include "Component.h"
#include "../Entity.h"

class Carrying final : public Component {
public:
    std::shared_ptr<Entity> item_carried;
};

#endif //INC_3_CARRYING_H
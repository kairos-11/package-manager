//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_HASINVENTORY_H
#define INC_3_HASINVENTORY_H
#include "Component.h"
#include "../Entity.h"
#include <map>


class HasInventory : public Component {
public:
    std::map<size_t, std::shared_ptr<Entity>> items;
    size_t strength; // weight
};

#endif //INC_3_HASINVENTORY_H
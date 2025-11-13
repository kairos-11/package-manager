//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_AMMOCONTAINER_H
#define INC_3_AMMOCONTAINER_H

#include "AmmoType.h"
#include "../ItemDescriptor.h"

class AmmoContainerDescriptor final :public ItemDescriptor {
public:
    AmmoType ammo_type;
    size_t max_bullets;
    size_t bullets;

    AmmoContainerDescriptor();
    [[nodiscard]] ItemType get_type() const override {return ItemType::AMMO_CONTAINER;}
    class Builder;
};


#endif //INC_3_AMMOCONTAINER_H
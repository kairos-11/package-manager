//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_WEAPONDESCRIPTOR_H
#define INC_3_WEAPONDESCRIPTOR_H

#include "../ItemDescriptor.h"
#include "../ammo_container_descriptor/AmmoType.h"

class WeaponDescriptor final : public ItemDescriptor {
public:
    double damage;
    size_t time_per_shoot;
    size_t time_per_reload;
    AmmoType ammo_type;
    size_t max_bullets;
    size_t bullets;

    WeaponDescriptor();
    [[nodiscard]] ItemType get_type() const override {return ItemType::WEAPON;}

    class Builder;
};


#endif //INC_3_WEAPONDESCRIPTOR_H
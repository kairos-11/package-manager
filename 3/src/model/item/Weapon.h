//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_WEAPON_H
#define INC_3_WEAPON_H


#include "Item.h"
#include "../descriptor/item_descriptor/weapon_descripter/WeaponDescriptor.h"

class Weapon final : public Item {
public:
    Weapon(WeaponDescriptor* descriptor, std::pair<size_t, size_t> pos);

    double shoot(); //given damage after calculating accuracy and dist coeff
    Weapon& reload();

    [[nodiscard]] double get_damage() const;
    [[nodiscard]] double get_weight() const;

    Weapon& set_damage(double damage);
    Weapon& set_time_per_shoot(size_t time);
    Weapon& set_time_per_reload(size_t time);
    Weapon& set_max_bullets(size_t bullets);
    Weapon& set_bullets(size_t bullets);
    Weapon& set_type(AmmoType type);

    void use(Agent& user) override;
};


#endif //INC_3_WEAPON_H
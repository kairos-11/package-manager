//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_WEAPONCONTROLLER_H
#define INC_3_WEAPONCONTROLLER_H

#include "ItemController.h"
#include "../../model/item/Weapon.h"

class WeaponController final : public ItemController {
public:

    void shoot(Weapon& weapon);
    void reload(Weapon& weapon);

    void use(Item& weapon, Character& character) override;
};


#endif //INC_3_WEAPONCONTROLLER_H
//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_AMMOCONTAINERCONTROLLER_H
#define INC_3_AMMOCONTAINERCONTROLLER_H

#include "ItemController.h"
#include "../../model/item/AmmoContainer.h"

class AmmoContainerController final : public ItemController {
public:
    void take_ammo(AmmoContainer& container, Character& character);

    void use(Item& container, Character& character) override;
};


#endif //INC_3_AMMOCONTAINERCONTROLLER_H
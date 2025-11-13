//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_MEDKITCONTROLLER_H
#define INC_3_MEDKITCONTROLLER_H

#include "ItemController.h"
#include "../../model/item/Medkit.h"

class MedkitController final : public ItemController {
public:

    void use(Item& medkit, Character& character) override;
};


#endif //INC_3_MEDKITCONTROLLER_H
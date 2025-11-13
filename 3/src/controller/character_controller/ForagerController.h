//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_FORAGERCONTROLLER_H
#define INC_3_FORAGERCONTROLLER_H

#include "CharacterController.h"
#include "../../model/character/Forager.h"

class ForagerController final : public CharacterController {
public:
    explicit ForagerController(Map& map);

    void pickup(Forager& forager, Item& item);

    void drop(Forager& forager, Item& item);
};


#endif //INC_3_FORAGERCONTROLLER_H
//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_SMARTCREATURECONTROLLER_H
#define INC_3_SMARTCREATURECONTROLLER_H

#include "CharacterController.h"
#include "../../model/character/SmartCreature.h"

class SmartCreatureController final : public CharacterController {
public:
    explicit SmartCreatureController(Map& map);

    void attack(SmartCreature& attacker, Character& other);

    void drop(SmartCreature& creature, Item& item);

    void pickup(SmartCreature& creature, Item& item);
};


#endif //INC_3_SMARTCREATURECONTROLLER_H
//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_WILDCREATURECONTROLLER_H
#define INC_3_WILDCREATURECONTROLLER_H

#include "CharacterController.h"
#include "../../model/character/WildCreature.h"

class WildCreatureController final : public CharacterController {
public:
    explicit WildCreatureController(Map& m);

    void attack(WildCreature& attacker, Character& victim);
};


#endif //INC_3_WILDCREATURECONTROLLER_H
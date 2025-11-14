//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_AGENTCONTROLLER_H
#define INC_3_AGENTCONTROLLER_H

#include "CharacterController.h"

class AgentController final : public CharacterController {
public:
    AgentController();

    void attack(Agent& attacker, Character& victim);

    void use(Agent& agent, Item& item);

    void reload(Agent& agent, Item& item);

    void pickup(Agent& agent, Item& item);

    void drop(Agent& agent, Item& item);
};


#endif //INC_3_AGENTCONTROLLER_H
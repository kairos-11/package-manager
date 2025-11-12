//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_AGENT_H
#define INC_3_AGENT_H

#include "Character.h"
#include "../descriptor/character_descriptor/agent_descriptor/AgentDescriptor.h"

class Agent final : public Character {
public:
    Agent(AgentDescriptor *agentDescriptor, std::pair<size_t, size_t> pos);

    [[nodiscard]] size_t get_weight() const;
    [[nodiscard]] std::map<size_t, ItemDescriptor&> get_inventory() const;

    Agent& attack(Character& victim);

    Agent& use(Item& item);

    Agent& equip(Weapon& weapon);

    Agent& pickup(Item& item);

    Agent& drop(Item& item);


    Agent& set_time_per_reload(size_t time);
    Agent& set_max_load(size_t max_load);
    Agent& set_accuracy(double accuracy);


    Agent& add_item(Item& item);
    Agent& remove_item(Item& item);
};


#endif //INC_3_AGENT_H
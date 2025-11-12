//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_AGENTDESCRIPTOR_H
#define INC_3_AGENTDESCRIPTOR_H

#include "../CharacterDescriptor.h"
#include "../../../item/Weapon.h"
#include "../CharacterDescriptorBuilder.h"
#include <map>
#include <memory>


class AgentDescriptor final : public CharacterDescriptor {
public:
    size_t time_per_reload;
    size_t max_load;
    double accuracy;
    std::map<size_t, std::shared_ptr<ItemDescriptor>&> inventory;
    std::shared_ptr<Weapon> weapon;
    AgentDescriptor();

    class Builder;
};


#endif //INC_3_AGENTDESCRIPTOR_H
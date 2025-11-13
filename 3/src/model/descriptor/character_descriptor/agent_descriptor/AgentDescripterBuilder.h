//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_AGENTDESCRUIPTERBUILDER_H
#define INC_3_AGENTDESCRUIPTERBUILDER_H

#include "AgentDescriptor.h"
#include "../CharacterDescriptorBuilder.h"


class AgentDescriptor::Builder : public CharacterDescriptorBuilder<AgentDescriptor, AgentDescriptor::Builder> {
public:
    Builder& set_time_per_reload(size_t time);

    Builder& set_max_load(size_t max_load);

    Builder& set_accuracy(double accuracy);

    Builder& set_inventory(const std::map<size_t, std::shared_ptr<ItemDescriptor>>& inventory);

    Builder& set_weapon(const std::shared_ptr<WeaponDescriptor>& weapon);
};

#endif //INC_3_AGENTDESCRUIPTERBUILDER_H
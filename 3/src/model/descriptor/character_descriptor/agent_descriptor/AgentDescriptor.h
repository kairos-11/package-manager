//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_AGENTDESCRIPTOR_H
#define INC_3_AGENTDESCRIPTOR_H

#include "../CharacterDescriptor.h"
#include <map>
#include <memory>

#include "../../../../controller/factories/FactoryTypes.h"
#include "../../item_descriptor/weapon_descripter/WeaponDescriptor.h"


class AgentDescriptor final : public CharacterDescriptor {
public:
    size_t time_per_reload;
    size_t max_load;
    double accuracy;
    std::map<size_t, std::shared_ptr<ItemDescriptor>&> inventory;
    std::shared_ptr<WeaponDescriptor> weapon;
    AgentDescriptor();

    [[nodiscard]] CharacterType get_type() const override {return CharacterType::AGENT;}

    class Builder;
};


#endif //INC_3_AGENTDESCRIPTOR_\
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_AGENTDESCRIPTOR_H
#define INC_3_AGENTDESCRIPTOR_H
#include "../default descriptors/DefaultCarryingDescriptor.h"
#include "../default descriptors/DefaultCharacterDescriptor.h"
#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultHasInventoryDescriptor.h"
#include "../default descriptors/DefaultMeleeDescriptor.h"
#include "../default descriptors/DefaultMovingDescriptor.h"
#include "../default descriptors/DefaultReloadingDescriptor.h"
#include "../default descriptors/DefaultShootingDescriptor.h"

class AgentDescriptor final :
    public DefaultDescriptor,
    public DefaultCharacterDescriptor,
    public DefaultShootingDescriptor,
    public DefaultHasInventoryDescriptor,
    public DefaultReloadingDescriptor,
    public DefaultCarryingDescriptor,
    public DefaultMeleeDescriptor,
    public DefaultMovingDescriptor {

public:
    explicit AgentDescriptor(const Entity& entity) :
    DefaultDescriptor(entity),
    DefaultCharacterDescriptor(entity),
    DefaultShootingDescriptor(entity),
    DefaultHasInventoryDescriptor(entity),
    DefaultReloadingDescriptor(entity),
    DefaultCarryingDescriptor(entity),
    DefaultMeleeDescriptor(entity),
    DefaultMovingDescriptor(entity){}
};

#endif //INC_3_AGENTDESCRIPTOR_H
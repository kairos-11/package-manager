//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_SMARTCREATUREDESCRIPTOR_H
#define INC_3_SMARTCREATUREDESCRIPTOR_H
#include "../default descriptors/DefaultCarryingDescriptor.h"
#include "../default descriptors/DefaultCharacterDescriptor.h"
#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultMeleeDescriptor.h"
#include "../default descriptors/DefaultMovingDescriptor.h"
#include "../default descriptors/DefaultShootingDescriptor.h"

class SmartCreatureDescriptor final :
    public DefaultDescriptor,
    public DefaultCharacterDescriptor,
    public DefaultShootingDescriptor,
    public DefaultMeleeDescriptor,
    public DefaultCarryingDescriptor,
    public DefaultMovingDescriptor{

public:
    explicit SmartCreatureDescriptor(const Entity& entity) :
        DefaultDescriptor(entity),
        DefaultCharacterDescriptor(entity),
        DefaultShootingDescriptor(entity),
        DefaultMeleeDescriptor(entity),
        DefaultCarryingDescriptor(entity),
        DefaultMovingDescriptor(entity){}
};

#endif //INC_3_SMARTCREATUREDESCRIPTOR_H
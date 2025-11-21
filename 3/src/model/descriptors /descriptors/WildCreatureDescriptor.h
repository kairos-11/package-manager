//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_WILDCREATUREDESCRIPTOR_H
#define INC_3_WILDCREATUREDESCRIPTOR_H
#include "../default descriptors/DefaultCharacterDescriptor.h"
#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultMeleeDescriptor.h"
#include "../default descriptors/DefaultMovingDescriptor.h"

class WildCreatureDescriptor final :
    public DefaultDescriptor,
    public DefaultCharacterDescriptor,
    public DefaultMeleeDescriptor,
    public DefaultMovingDescriptor{

public:
    explicit WildCreatureDescriptor(const Entity& entity) :
        DefaultDescriptor(entity),
        DefaultCharacterDescriptor(entity),
        DefaultMeleeDescriptor(entity),
        DefaultMovingDescriptor(entity){}

};

#endif //INC_3_WILDCREATUREDESCRIPTOR_H
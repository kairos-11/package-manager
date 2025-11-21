//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_FORAGERDESCRIPTOR_H
#define INC_3_FORAGERDESCRIPTOR_H
#include "../default descriptors/DefaultCharacterDescriptor.h"
#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultHasInventoryDescriptor.h"
#include "../default descriptors/DefaultMovingDescriptor.h"

class ForagerDescriptor final :
    DefaultDescriptor,
    DefaultCharacterDescriptor,
    DefaultHasInventoryDescriptor,
    DefaultMovingDescriptor{

public:
    explicit ForagerDescriptor(const Entity& entity) :
        DefaultDescriptor(entity),
        DefaultCharacterDescriptor(entity),
        DefaultHasInventoryDescriptor(entity),
        DefaultMovingDescriptor(entity){}
};

#endif //INC_3_FORAGERDESCRIPTOR_H
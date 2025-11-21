//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_AMMOCONTAINERDESCRIPTOR_H
#define INC_3_AMMOCONTAINERDESCRIPTOR_H
#include "../default descriptors/DefaultCountableInsideDescriptor.h"
#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultItemDescriptor.h"
#include "../default descriptors/DefaultAmmoTypeInsideDescriptor.h"

class AmmoContainerDescriptor final :
    public DefaultDescriptor,
    public DefaultItemDescriptor,
    public DefaultCountableInsideDescriptor,
    public DefaultAmmoTypeInsideDescriptor {

public:
    explicit AmmoContainerDescriptor(const Entity& entity):
    DefaultDescriptor(entity),
    DefaultItemDescriptor(entity),
    DefaultCountableInsideDescriptor(entity),
    DefaultAmmoTypeInsideDescriptor(entity) {}
};

#endif //INC_3_AMMOCONTAINERDESCRIPTOR_H
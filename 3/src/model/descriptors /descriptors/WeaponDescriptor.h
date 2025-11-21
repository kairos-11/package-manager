//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_WEAPONDESCRIPTOR_H
#define INC_3_WEAPONDESCRIPTOR_H

#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultItemDescriptor.h"
#include "../default descriptors/DefaultReloadableDescriptor.h"
#include "../default descriptors/DefaultShootableDescriptor.h"
#include "../default descriptors/DefaultAmmoTypeInsideDescriptor.h"

class WeaponDescriptor final :
    public DefaultDescriptor,
    public DefaultItemDescriptor,
    public DefaultShootableDescriptor,
    public DefaultReloadableDescriptor,
    public DefaultAmmoTypeInsideDescriptor {
public:
    explicit WeaponDescriptor(const Entity& entity):
            DefaultDescriptor(entity),
            DefaultItemDescriptor(entity),
            DefaultShootableDescriptor(entity),
            DefaultReloadableDescriptor(entity),
            DefaultAmmoTypeInsideDescriptor(entity) {}
};




#endif //INC_3_WEAPONDESCRIPTOR_H
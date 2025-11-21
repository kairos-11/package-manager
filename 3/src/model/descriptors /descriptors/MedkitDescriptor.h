//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MEDKITDESCRIPTOR_H
#define INC_3_MEDKITDESCRIPTOR_H
#include "../default descriptors/DefaultCountableInsideDescriptor.h"
#include "../default descriptors/DefaultDescriptor.h"
#include "../default descriptors/DefaultItemDescriptor.h"


class MedkitDescriptor final :
    public DefaultDescriptor,
    public DefaultItemDescriptor,
    public DefaultCountableInsideDescriptor {
public:
    explicit MedkitDescriptor(const Entity& entity):
        DefaultDescriptor(entity),
        DefaultItemDescriptor(entity),
        DefaultCountableInsideDescriptor(entity) {}

};

#endif //INC_3_MEDKITDESCRIPTOR_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_HASINVENTORYDESCRIPTOR_H
#define INC_3_HASINVENTORYDESCRIPTOR_H
#include <map>

#include "../default descriptors/DefaultItemDescriptor.h"

class HasInventoryDescriptor{
public:
    virtual ~HasInventoryDescriptor() = default;

    virtual std::map<size_t, DefaultItemDescriptor> get_inventory() const = 0;
};

#endif //INC_3_HASINVENTORYDESCRIPTOR_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTHASINVENTORYDESCRIPTOR_H
#define INC_3_DEFAULTHASINVENTORYDESCRIPTOR_H
#include "../character interfaces/HasInventoryDescriptor.h"

class DefaultHasInventoryDescriptor : public virtual HasInventoryDescriptor {
protected:
    std::map<size_t, DefaultItemDescriptor> inventory;
public:
    explicit DefaultHasInventoryDescriptor(std::map<size_t, DefaultItemDescriptor> inventory);
    explicit DefaultHasInventoryDescriptor(const Entity& entity);

    std::map<size_t, DefaultItemDescriptor> get_inventory() const override;
};

#endif //INC_3_DEFAULTHASINVENTORYDESCRIPTOR_H
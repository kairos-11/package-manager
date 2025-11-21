//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTITEMDESCRIPTOR_H
#define INC_3_DEFAULTITEMDESCRIPTOR_H

#include "../../entities/Entity.h"
#include "../item interfaces/ItemDescriptor.h"

class DefaultItemDescriptor : public virtual ItemDescriptor {
protected:
    size_t weight;
    bool usable;
public:
    DefaultItemDescriptor(size_t weight, bool usable);
    explicit DefaultItemDescriptor(const Entity& entity);

    size_t get_weight() const override;
    bool is_usable() const override;
};

#endif //INC_3_DEFAULTITEMDESCRIPTOR_H
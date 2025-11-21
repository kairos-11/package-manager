//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTCOUNTABLEINSIDEDESCRIPTOR_H
#define INC_3_DEFAULTCOUNTABLEINSIDEDESCRIPTOR_H
#include "../../entities/Entity.h"
#include "../item interfaces/CountableInsideDescriptor.h"

class DefaultCountableInsideDescriptor : public virtual CountableInsideDescriptor {
protected:
    size_t current_count;
    size_t max_count;
public:
    DefaultCountableInsideDescriptor(size_t current_count, size_t max_count);
    explicit DefaultCountableInsideDescriptor(const Entity& entity);

    size_t get_current_count() const override;
    size_t get_max_count() const override;
};

#endif //INC_3_DEFAULTCOUNTABLEINSIDEDESCRIPTOR_H
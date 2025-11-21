//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTSHOOTABLEDESCRIPTOR_H
#define INC_3_DEFAULTSHOOTABLEDESCRIPTOR_H

#include "../../entities/Entity.h"
#include "../item interfaces/ShootableDescriptor.h"

class DefaultShootableDescriptor : public virtual ShootableDescriptor {
protected:
    size_t time_for_shot;
public:
    explicit DefaultShootableDescriptor(size_t time_for_shot);
    explicit DefaultShootableDescriptor(const Entity& entity);

    size_t get_time_for_shot() const override;
};

#endif //INC_3_DEFAULTSHOOTABLEDESCRIPTOR_H
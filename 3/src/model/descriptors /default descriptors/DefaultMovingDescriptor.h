//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTMOVINGDESCRIPTOR_H
#define INC_3_DEFAULTMOVINGDESCRIPTOR_H
#include "../../entities/Entity.h"
#include "../character interfaces/MovingDescriptor.h"

class DefaultMovingDescriptor : public virtual MovingDescriptor {
protected:
    size_t time_for_step;
    size_t view_radius;
public:
    DefaultMovingDescriptor(size_t time_for_step, size_t view_radius);
    explicit DefaultMovingDescriptor(const Entity& entity);

    size_t get_time_for_step() const override;
    size_t get_view_radius() const override;
};

#endif //INC_3_DEFAULTMOVINGDESCRIPTOR_H
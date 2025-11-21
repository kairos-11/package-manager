//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTRELOADABLEDESCRIPTOR_H
#define INC_3_DEFAULTRELOADABLEDESCRIPTOR_H

#include "../../entities/Entity.h"
#include "../item interfaces/ReloadableDescriptor.h"

class DefaultReloadableDescriptor : public virtual ReloadableDescriptor {
protected:
    size_t time_for_reload;
public:
    explicit DefaultReloadableDescriptor(size_t time_for_reload);
    explicit DefaultReloadableDescriptor(const Entity& entity);

    size_t get_time_for_reload() const override;
};

#endif //INC_3_DEFAULTRELOADABLEDESCRIPTOR_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTRELOADINGDESCRIPTOR_H
#define INC_3_DEFAULTRELOADINGDESCRIPTOR_H
#include "../../entities/Entity.h"
#include "../character interfaces/ReloadingDescriptor.h"

class DefaultReloadingDescriptor : public virtual ReloadingDescriptor {
protected:
    size_t time_for_reload;
public:
    explicit DefaultReloadingDescriptor(size_t time_for_reload);
    explicit DefaultReloadingDescriptor(const Entity& entity);

    size_t get_time_for_reload() const override;
};

#endif //INC_3_DEFAULTRELOADINGDESCRIPTOR_H
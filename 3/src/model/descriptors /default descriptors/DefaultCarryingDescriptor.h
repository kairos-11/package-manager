//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTCARRYINGDESCRIPTOR_H
#define INC_3_DEFAULTCARRYINGDESCRIPTOR_H
#include "../character interfaces/CarryingDescriptor.h"

class DefaultCarryingDescriptor : public virtual CarryingDescriptor {
protected:
    WeaponDescriptor carried;
public:
    explicit DefaultCarryingDescriptor(WeaponDescriptor carried);
    explicit DefaultCarryingDescriptor(const Entity& entity);

    WeaponDescriptor get_carried() const override;
};

#endif //INC_3_DEFAULTCARRYINGDESCRIPTOR_H
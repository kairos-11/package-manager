//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTAMMOTYPEINSIDEDESCRIPTOR_H
#define INC_3_DEFAULTAMMOTYPEINSIDEDESCRIPTOR_H

#include "../../entities/Entity.h"
#include "../item interfaces/AmmoTypeInsideDescriptor.h"

class DefaultAmmoTypeInsideDescriptor : public virtual AmmoTypeInsideDescriptor {
protected:
    std::string ammo_type;
public:
    explicit DefaultAmmoTypeInsideDescriptor(std::string ammo_type);
    explicit DefaultAmmoTypeInsideDescriptor(const Entity& entity);

    std::string get_ammo_type() const override;
};

#endif //INC_3_DEFAULTAMMOTYPEINSIDEDESCRIPTOR_H
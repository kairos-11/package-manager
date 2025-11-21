//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_CARRYINGDESCRIPTOR_H
#define INC_3_CARRYINGDESCRIPTOR_H

#include "../descriptors/WeaponDescriptor.h"

class CarryingDescriptor {
public:
    virtual ~CarryingDescriptor() = default;

    virtual WeaponDescriptor get_carried() const = 0;
};

#endif //INC_3_CARRYINGDESCRIPTOR_H
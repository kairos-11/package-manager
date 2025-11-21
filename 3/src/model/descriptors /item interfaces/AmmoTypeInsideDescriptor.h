//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_AMMOTYPEINSIDEDESCRIPTOR_H
#define INC_3_AMMOTYPEINSIDEDESCRIPTOR_H
#include <string>

class AmmoTypeInsideDescriptor {
public:
    virtual ~AmmoTypeInsideDescriptor() = default;

    virtual std::string get_ammo_type() const = 0;
};

#endif //INC_3_AMMOTYPEINSIDEDESCRIPTOR_H
//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_SMARTCREATUREDESCRIPTOR_H
#define INC_3_SMARTCREATUREDESCRIPTOR_H

#include "../CharacterDescriptor.h"
#include "../../../item/Weapon.h"

class SmartCreatureDescriptor : public CharacterDescriptor {
public:
    std::shared_ptr<Weapon> weapon;
    double accuracy;

    class Builder;
};


#endif //INC_3_SMARTCREATUREDESCRIPTOR_H
//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_WILDCREATUREDESCRIPTOR_H
#define INC_3_WILDCREATUREDESCRIPTOR_H

#include "../CharacterDescriptor.h"

class WildCreatureDescriptor final : public CharacterDescriptor {
public:
    double accuracy{};
    double damage{};

    class Builder;
};


#endif //INC_3_WILDCREATUREDESCRIPTOR_H
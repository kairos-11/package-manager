//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_WILDCREATUREDESCRIPTORBUILDER_H
#define INC_3_WILDCREATUREDESCRIPTORBUILDER_H

#include "WildCreatureDescriptor.h"
#include "../CharacterDescriptorBuilder.h"

class WildCreatureDescriptor::Builder : public CharacterDescriptorBuilder<WildCreatureDescriptor, WildCreatureDescriptor::Builder> {
public:
    Builder& set_accuracy(double accuracy);

    Builder& set_damage(double damage);
};

#endif //INC_3_WILDCREATUREDESCRIPTORBUILDER_H
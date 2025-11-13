//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_SMARTCREATUREDESCRIPTORBUILDER_H
#define INC_3_SMARTCREATUREDESCRIPTORBUILDER_H

#include "SmartCreatureDescriptor.h"
#include "../CharacterDescriptorBuilder.h"


class SmartCreatureDescriptor::Builder : public CharacterDescriptorBuilder<AgentDescriptor, SmartCreatureDescriptor::Builder> {
public:

    Builder& set_accuracy(double accuracy);

    Builder& set_weapon(const std::shared_ptr<ItemDescriptor>& inventory);
};

#endif //INC_3_SMARTCREATUREDESCRIPTORBUILDER_H
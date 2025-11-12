//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_FORAGERDESCRIPTORBUILDER_H
#define INC_3_FORAGERDESCRIPTORBUILDER_H

#include "ForagerDescriptor.h"
#include "../CharacterDescriptorBuilder.h"

class ForagerDescriptor::Builder : public CharacterDescriptorBuilder<ForagerDescriptor, ForagerDescriptor::Builder> {
public:
    Builder& set_inventory(const std::map<size_t, std::shared_ptr<ItemDescriptor>>& inventory);
};

#endif //INC_3_FORAGERDESCRIPTORBUILDER_H
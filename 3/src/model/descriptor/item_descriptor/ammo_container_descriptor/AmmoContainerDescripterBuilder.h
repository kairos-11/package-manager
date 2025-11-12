//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_AMMOCONTAINERDESCRIPTERBUILDER_H
#define INC_3_AMMOCONTAINERDESCRIPTERBUILDER_H

#include "AmmoContainerDescriptor.h"
#include "../ItemDescriptorBuilder.h"

class AmmoContainerDescriptor::Builder : public ItemDescriptorBuilder<AmmoContainerDescriptor, AmmoContainerDescriptor::Builder> {
public:
    Builder& set_type(AmmoType type);

    Builder& set_max_bullets(size_t max_bullets);

    Builder& set_bullets(size_t bullets);
};

#endif //INC_3_AMMOCONTAINERDESCRIPTERBUILDER_H
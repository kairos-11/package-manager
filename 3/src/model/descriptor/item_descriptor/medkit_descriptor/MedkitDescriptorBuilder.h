//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_MEDKITDESCRIPTORBUILDER_H
#define INC_3_MEDKITDESCRIPTORBUILDER_H

#include "MedkitDescriptor.h"
#include "../ItemDescriptorBuilder.h"

class MedkitDescriptor::Builder : public ItemDescriptorBuilder<MedkitDescriptor, MedkitDescriptor::Builder> {
public:
    Builder& set_health(double health);

    Builder& set_time_per_use(size_t time);
};

#endif //INC_3_MEDKITDESCRIPTORBUILDER_H
//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_WEAPONDESCRIPTORBUILDER_H
#define INC_3_WEAPONDESCRIPTORBUILDER_H

#include "WeaponDescriptor.h"
#include "../ItemDescriptorBuilder.h"

class WeaponDescriptor::Builder : public ItemDescriptorBuilder<WeaponDescriptor, WeaponDescriptor::Builder> {
public:
    Builder& set_type(AmmoType type);

    Builder& set_max_bullets(size_t max_bullets);

    Builder& set_bullets(size_t bullets);

    Builder& set_damage(double damage);

    Builder& set_time_per_shoot(size_t time);

    Builder& set_time_per_reload(size_t time);


};

#endif //INC_3_WEAPONDESCRIPTORBUILDER_H
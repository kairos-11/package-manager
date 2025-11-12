//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_CONTAINER_H
#define INC_3_CONTAINER_H

#include "Item.h"
#include "../descriptor/item_descriptor/ammo_container_descriptor/AmmoContainerDescriptor.h"

class AmmoContainer final : public Item {
public:
    AmmoContainer(AmmoContainerDescriptor* descriptor, std::pair<size_t, size_t> pos);

    [[nodiscard]] size_t get_max_bullets() const;
    [[nodiscard]] size_t get_bullets() const;
    [[nodiscard]] size_t get_weight() const;

    AmmoContainer& set_max_bullets(size_t bullets);
    AmmoContainer& set_bullets(size_t bullets);
    AmmoContainer& set_type(AmmoType type);

    size_t take_ammo(size_t bullets);

    void use(Agent& user) override;
};


#endif //INC_3_CONTAINER_H
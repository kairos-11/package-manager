//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_FORAGER_H
#define INC_3_FORAGER_H

#include "Character.h"
#include "../descriptor/character_descriptor/forager_descriptor/ForagerDescriptor.h"
#include "../item/Item.h"


class Forager final : public Character {
public:
    Forager(Forager* descriptor, std::pair<size_t, size_t> pos);

    [[nodiscard]] std::map<size_t, ItemDescriptor&> get_inventory() const;

    Forager& pickup(Item& item);
    Forager& drop(Item& item);
};


#endif //INC_3_FORAGER_H
//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_SMARTCREATURE_H
#define INC_3_SMARTCREATURE_H

#include "Character.h"
#include "../descriptor/character_descriptor/smart_creature_descriptor/SmartCreatureDescriptor.h"

class SmartCreature final : public Character {
public:
    SmartCreature(const SmartCreatureDescriptor* descriptor, std::pair<size_t, size_t> pos);

    SmartCreature& attack(Character& other);

    [[nodiscard]] Weapon& get_weapon() const;
    [[nodiscard]] double get_accuracy() const;

    SmartCreature& drop(Item& item);
    SmartCreature& pickup(Item& item);
};


#endif //INC_3_SMARTCREATURE_H
//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_WILDCREATURE_H
#define INC_3_WILDCREATURE_H

#include "Character.h"
#include "../descriptor/character_descriptor/wild_creature_descriptor/WildCreatureDescriptor.h"

class WildCreature final : public Character {
public:
    WildCreature(CharacterDescriptor* descriptor, std::pair<size_t, size_t> pos);

    WildCreature& attack(Character& victim);

    [[nodiscard]] double get_damage() const;
    [[nodiscard]] double get_accuracy() const;
};


#endif //INC_3_WILDCREATURE_H
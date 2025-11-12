//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_CHARACTER_H
#define INC_3_CHARACTER_H
#include <utility>

#include "../descriptor/character_descriptor/CharacterDescriptor.h"

class Character {
protected:
    CharacterDescriptor* descriptor;
    std::pair<size_t, size_t> pos;
public:
    Character(CharacterDescriptor* descriptor, std::pair<size_t, size_t> pos);

    virtual ~Character();

    [[nodiscard]] bool isAlive() const;

    Character& move(size_t x, size_t y);

    Character& move(std::pair<size_t, size_t> pos);

    Character& take_damage(double damage);

    Character& set_max_health(double health);
    Character& set_health(double health);
    Character& set_max_time(size_t time);
    Character& set_time(size_t time);
    Character& set_time_per_step(size_t time_per_step);
    Character& set_view_radius(size_t radius);
    Character& set_name(std::string name);

};


#endif //INC_3_CHARACTER_H
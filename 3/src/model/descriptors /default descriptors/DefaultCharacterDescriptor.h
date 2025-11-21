//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTCHARACTERDESCRIPTOR_H
#define INC_3_DEFAULTCHARACTERDESCRIPTOR_H

#include "../../entities/Entity.h"
#include "../character interfaces/CharacterDescriptor.h"

class DefaultCharacterDescriptor : public virtual CharacterDescriptor {
protected:
    size_t max_time;
    size_t current_time;
    double max_health;
    double current_health;
public:
    DefaultCharacterDescriptor(std::string name, size_t max_time, size_t current_time, double max_health, double current_health);
    explicit DefaultCharacterDescriptor(const Entity& entity);

    size_t get_max_time() const override;
    size_t get_current_time() const override;
    double get_max_health() const override;
    double get_current_health() const override;

};

#endif //INC_3_DEFAULTCHARACTERDESCRIPTOR_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTMELEEDESCRIPTOR_H
#define INC_3_DEFAULTMELEEDESCRIPTOR_H
#include "../../entities/Entity.h"
#include "../character interfaces/MeleeDescriptor.h"

class DefaultMeleeDescriptor : public virtual MeleeDescriptor {
protected:
    double damage;
    double accuracy;
public:
    DefaultMeleeDescriptor(double damage, double accuracy);
    explicit DefaultMeleeDescriptor(const Entity& entity);

    double get_damage() const override;
    double get_accuracy() const override;
};

#endif //INC_3_DEFAULTMELEEDESCRIPTOR_H
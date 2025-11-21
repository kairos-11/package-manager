//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTSHOOTINGDESCRIPTOR_H
#define INC_3_DEFAULTSHOOTINGDESCRIPTOR_H
#include "../../entities/Entity.h"
#include "../character interfaces/ShootingDescriptor.h"

class DefaultShootingDescriptor : public virtual ShootingDescriptor {
protected:
    double damage;
    double accuracy;
    size_t time_for_shot;
public:
    DefaultShootingDescriptor(double damage, double accuracy, double time_for_shot);
    explicit DefaultShootingDescriptor(const Entity& entity);

    double get_damage() const override;
    double get_accuracy() const override;
    size_t get_time_for_shot() const override;
};

#endif //INC_3_DEFAULTSHOOTINGDESCRIPTOR_H
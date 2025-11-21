//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_SHOOTINGDESCRIPTOR_H
#define INC_3_SHOOTINGDESCRIPTOR_H
#include <memory>

class ShootingDescriptor{
public:
    virtual ~ShootingDescriptor() = default;

    virtual double get_damage() const = 0;
    virtual double get_accuracy() const = 0;
    virtual size_t get_time_for_shot() const = 0;
};

#endif //INC_3_SHOOTINGDESCRIPTOR_H
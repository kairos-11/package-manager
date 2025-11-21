//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_SHOOTABLEDESCRIPTOR_H
#define INC_3_SHOOTABLEDESCRIPTOR_H
#include <memory>

class ShootableDescriptor{
public:
    virtual ~ShootableDescriptor() = default;

    virtual size_t get_time_for_shot() const = 0;
};

#endif //INC_3_SHOOTABLEDESCRIPTOR_H
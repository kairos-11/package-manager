//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MOVINGDESCRIPTOR_H
#define INC_3_MOVINGDESCRIPTOR_H
#include <memory>

class MovingDescriptor{
public:
    virtual ~MovingDescriptor() = default;

    virtual size_t get_time_for_step() const = 0;
    virtual size_t get_view_radius() const = 0;
};

#endif //INC_3_MOVINGDESCRIPTOR_H
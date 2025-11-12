//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_CHARACTERDESCRIPTOR_H
#define INC_3_CHARACTERDESCRIPTOR_H

#include "../BaseDescriptor.h"

class CharacterDescriptor : public BaseDescriptor {
public:
    double max_health;
    double health;
    size_t max_time;
    size_t time;
    size_t time_per_step;
    size_t view_radius;
};


#endif //INC_3_CHARACTERDESCRIPTOR_H
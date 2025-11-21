//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MOVING_H
#define INC_3_MOVING_H
#include "Component.h"

class Moving : public Component {
public:
    size_t time_for_step;
    size_t view_radius;
};

#endif //INC_3_MOVING_H
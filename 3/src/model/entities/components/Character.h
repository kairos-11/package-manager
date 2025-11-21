//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_LIVE_H
#define INC_3_LIVE_H
#include "Component.h"

class Character : public Component {
public:
    double max_health;
    double current_health;

    size_t max_time;
    size_t current_time;
};

#endif //INC_3_LIVE_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_SHOOTABLE_H
#define INC_3_SHOOTABLE_H
#include "Component.h"

class Shootable : public Component {
public:
    size_t time_for_shot;
    double damage;
};

#endif //INC_3_SHOOTABLE_H
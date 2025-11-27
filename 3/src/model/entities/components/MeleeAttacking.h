//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MELEEATTACKING_H
#define INC_3_MELEEATTACKING_H
#include "Component.h"

class MeleeAttacking : public Component {
public:
    double damage;
    double accuracy;

    size_t time_for_melee;
};

#endif //INC_3_MELEEATTACKING_H
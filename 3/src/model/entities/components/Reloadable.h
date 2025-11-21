//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_RELOADABLE_H
#define INC_3_RELOADABLE_H
#include "Component.h"

class Reloadable : public Component {
public:
    size_t time_for_reload;
};

#endif //INC_3_RELOADABLE_H
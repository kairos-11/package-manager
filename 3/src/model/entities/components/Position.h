//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_POSITION_H
#define INC_3_POSITION_H
#include <utility>

#include "Component.h"

class Position : public Component {
public:
    std::pair<int, int> position;
};

#endif //INC_3_POSITION_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MOVEMARK_H
#define INC_3_MOVEMARK_H
#include "Component.h"

class MoveMark : public Component {
public:
    std::pair<size_t, size_t> destination;
};

#endif //INC_3_MOVEMARK_H
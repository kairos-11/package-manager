//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_COUNTABLEINSIDE_H
#define INC_3_COUNTABLEINSIDE_H
#include "Component.h"

class CountableInside : public Component {
public:
    size_t current_count;
    size_t max_count;
};

#endif //INC_3_COUNTABLEINSIDE_H
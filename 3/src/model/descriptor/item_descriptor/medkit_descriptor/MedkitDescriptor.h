//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_AIDDESCRIPTOR_H
#define INC_3_AIDDESCRIPTOR_H

#include "../ItemDescriptor.h"

class MedkitDescriptor : public ItemDescriptor {
public:
    double health;
    size_t time_per_use;

    MedkitDescriptor();
    class Builder;
};


#endif //INC_3_AIDDESCRIPTOR_H
//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_ITEMDESCRIPTOR_H
#define INC_3_ITEMDESCRIPTOR_H
#include "../Descriptor.h"

class ItemDescriptor{
public:
    virtual ~ItemDescriptor() = default;

    virtual size_t get_weight() const = 0;
    virtual bool is_usable() const = 0;
};

#endif //INC_3_ITEMDESCRIPTOR_H
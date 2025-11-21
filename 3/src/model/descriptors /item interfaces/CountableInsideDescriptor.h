//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_COUNTABLEINSIDEDESCRIPTOR_H
#define INC_3_COUNTABLEINSIDEDESCRIPTOR_H

#include <memory>

class CountableInsideDescriptor{
public:
    virtual ~CountableInsideDescriptor() = default;

    virtual size_t get_current_count() const = 0;
    virtual size_t get_max_count() const = 0;
};

#endif //INC_3_COUNTABLEINSIDEDESCRIPTOR_H
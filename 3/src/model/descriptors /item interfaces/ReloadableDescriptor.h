//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_RELOADABLEDESCRIPTOR_H
#define INC_3_RELOADABLEDESCRIPTOR_H
#include <memory>

class ReloadableDescriptor{
public:
    virtual ~ReloadableDescriptor() = default;

    virtual size_t get_time_for_reload() const = 0;
};

#endif //INC_3_RELOADABLEDESCRIPTOR_H
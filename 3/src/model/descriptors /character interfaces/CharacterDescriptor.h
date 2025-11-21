//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_CHARACTERDESCRIPTOR_H
#define INC_3_CHARACTERDESCRIPTOR_H
#include <memory>

class CharacterDescriptor{
public:
    virtual ~CharacterDescriptor() = default;

    virtual size_t get_max_time() const = 0;
    virtual size_t get_current_time() const = 0;

    virtual double get_max_health() const = 0;
    virtual double get_current_health() const = 0;
};

#endif //INC_3_CHARACTERDESCRIPTOR_H
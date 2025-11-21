//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DEFAULTDESCRIPTOR_H
#define INC_3_DEFAULTDESCRIPTOR_H

#include "../Descriptor.h"
#include "../../entities/Entity.h"

class DefaultDescriptor : public virtual Descriptor {
protected:
    uint32_t id;
    std::string name;
public:
    DefaultDescriptor(uint32_t id, std::string name);

    explicit DefaultDescriptor(const Entity& entity);

    uint32_t get_id() const override {return id; };
    std::string get_name() const override {return name; };
};

#endif //INC_3_DEFAULTDESCRIPTOR_H
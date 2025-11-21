//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DESCRIPTOR_H
#define INC_3_DESCRIPTOR_H
#include <string>
#include <memory>

class Descriptor {
public:
    virtual ~Descriptor() = default;

    virtual uint32_t get_id() const = 0;
    virtual std::string get_name() const = 0; // get_name from entity, if tile => "tile", agent => "agent"

};
#endif //INC_3_DESCRIPTOR_H
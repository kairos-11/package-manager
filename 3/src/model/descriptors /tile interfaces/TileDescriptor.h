//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_TILEDESCRIPTOR_H
#define INC_3_TILEDESCRIPTOR_H
#include <string>
#include <vector>

#include "../item interfaces/ItemDescriptor.h"

class TileDescriptor {
public:
    virtual ~TileDescriptor() {}

    virtual std::string get_tile_type() const = 0;

    virtual std::vector<ItemDescriptor> get_items() const = 0;
};

#endif //INC_3_TILEDESCRIPTOR_H
//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_DEFAULTTILEDESCRIPTOR_H
#define INC_3_DEFAULTTILEDESCRIPTOR_H
#include "../../entities/Entity.h"
#include "../tile interfaces/TileDescriptor.h"

class DefaultTileDescriptor : public virtual TileDescriptor {
protected:
    std::string tile_type;
    std::vector<ItemDescriptor> items;

public:
    DefaultTileDescriptor(std::string tile_type, std::vector<ItemDescriptor> items);
    explicit DefaultTileDescriptor(const Entity& entity);

    std::string get_tile_type() const override;
    std::vector<ItemDescriptor> get_items() const override;
};

#endif //INC_3_DEFAULTTILEDESCRIPTOR_H
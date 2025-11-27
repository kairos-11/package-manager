//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_DROPSYSTEM_H
#define INC_3_DROPSYSTEM_H

#include <stdexcept>
#include "../../repository/level/Level.h"
#include "../components/DropperMark.h"
#include "../components/DropTargetMark.h"
#include "../components/Item.h"
#include "../components/Character.h"
#include "../components/Position.h"
#include "../components/Carrying.h"
#include "../components/ContainerTile.h"
#include "../components/HasInventory.h"






class DropSystem {
public:
    bool update(Level& level){
        auto droppers = level.query<DropperMark, Character, Position>();
        auto targets = level.query<DropTargetMark, Item>();

        if (droppers.empty() || targets.empty()){
            throw std::invalid_argument("No droppers or items to be dropped in repository");
        }

        for (auto& dropper : droppers){
            auto position = level.get<Position>(dropper)->position;

            for (auto& target : targets){

                bool item_dropped = false;

                if (level.get<Carrying>(dropper)
                && level.get<Carrying>(dropper)->item_carried->get_id() == target->get_id){
                    
                    level.get<Carrying>(dropper)->item_carried = nullptr;
                    item_dropped = true;
                    
                } else if (level.get<HasInventory>(dropper)){
                    auto& items = leve.get<HasInventory>(dropper)->items;
                    std::erase_if(items, [&target](const auto& pair){
                        return pair.second == target;
                    });

                    item_dropped = true;
                }

                if (item_dropped == false) { return false; }

                auto& tile = level.get_map()[position.first][position.second];

                if (!tile.has_component<ContainerTile>()){
                    tile.add_component<ContainerTile>();
                }
                tile.get_component<ContainerTile>()->items.insert(target);
                return true;
            }
        }
        
    }
};

#endif //INC_3_DROPSYSTEM_H
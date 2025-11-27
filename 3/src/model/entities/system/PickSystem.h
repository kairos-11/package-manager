//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_PICKSYSTEM_H
#define INC_3_PICKSYSTEM_H

#include <stdexcept>
#include "../../repository/level/Level.h"
#include "../components/Position.h"
#include "../components/Character.h"
#include "../components/PickerMark.h"
#include "../components/Picking.h"
#include "../components/PickTargetMark.h"
#include "../components/HasInventory.h"
#include "../components/Item.h"
#include "../components/Carrying.h"
#include "../components/ContainerTile.h"


#include <utility>


class PickSystem {
public:
    bool update(Level& level){
        auto pickers = level.query<PickerMark, Character, Position, Picking>();
        auto targets = level.query<PickTargetMark, Item, Position>();

        if (pickers.empty() || targets.empty()){
            throw std::invalid_argument("No pickers or items to be picked in repository");
        }

        for (auto& picker : pickers){
            auto position = level.get<Position>(picker)->position;

            for (auto& target : targets){
                if (position != level.get<Position>(target)->position){
                    throw std::invalid_argument("Picker and target are in different places");
                }

                bool item_picked = false;

                if (level.get<HasInventory>(picker)){
                    auto has_inv = level.get<HasInventory>(picker);

                    size_t total = 0;
                    for (const auto& [slot, item] : has_inv->items){
                        total += item->get_component<Item>()->weight;
                    }

                    if (has_inv->strength - target->get_component<Item>()->weight >= total){
                        size_t max_key = 0;
                        if (!has_inv->items.empty()) {
                            max_key = has_inv->items.rbegin()->first;
                        }
                        has_inv->items[max_key + 1] = target;
                        item_picked = true;
                    }
                }
                if (!item_picked && level.get<Carrying>(picker) && level.get<Carrying>(picker)->item == nullptr){
                        level.get<Carrying>(picker)->item = target;
                        item_picked = true
                }
                if (item_picked == false) { return false; }

                auto& tile = level.get_map()[position.first][position.second];
                if (!tile.has_component<ContainerTile>()){
                    throw std::invalid_argument("Tile is not a container, item couldnt have been placed there");
                }
                tile.get_component<ContainerTile>()->items.erase(target);
                if (tile.get_component<ContainerTile>()->items.empty()){
                    tile.remove_component<ContainerTile>();
                }

                return true;
            }
        }
    }
};

#endif //INC_3_PICKSYSTEM_H
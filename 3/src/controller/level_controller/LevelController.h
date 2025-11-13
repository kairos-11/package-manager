//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_LEVELCONTROLLER_H
#define INC_3_LEVELCONTROLLER_H

#include "MapController.h"
#include "../../model/level/Level.h"

class LevelController {
private:
    Level& level;
    MapController& map_controller;
public:
    explicit LevelController(Level& level);

    bool add_team_member(size_t team_ind, std::shared_ptr<Character> character);
    bool remove_team_member(size_t team_ind, std::shared_ptr<Character> character);

    bool drop_item(Character& from, std::shared_ptr<Item> item);
    bool pickup_item(Character& to, std::shared_ptr<Item> item);

    Level& get_level();

    void tick(); // will be called from RoundController to update level ig ?
};


#endif //INC_3_LEVELCONTROLLER_H
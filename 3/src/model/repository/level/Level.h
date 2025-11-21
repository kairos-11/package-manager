//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_LEVEL_H
#define INC_3_LEVEL_H

#include "utility"
#include "../../entities/Entity.h"
#include "../matrix/Matrix.h"

class Level {
private:
    std::pair<std::vector<std::shared_ptr<Entity>>, std::vector<std::shared_ptr<Entity>>> teams;
    Matrix<Entity> tiles;
    size_t time_for_tick;


public:
    Level();
    Level(std::pair<std::vector<std::shared_ptr<Entity>>, std::vector<std::shared_ptr<Entity>>> teams, Matrix<Entity> tiles);


    [[nodiscard]] size_t get_width() const;
    [[nodiscard]] size_t get_height() const;
    [[nodiscard]] size_t get_time_for_tick() const;
    [[nodiscard]] std::pair<std::vector<std::shared_ptr<Entity>>, std::vector<std::shared_ptr<Entity>>>& get_teams();
    [[nodiscard]] Matrix<Entity>& get_map();
    [[nodiscard]] Entity& at(size_t row, size_t col);
    [[nodiscard]] const Entity& at(size_t row, size_t col) const;

    Level& add_team_member(size_t team_ind, std::shared_ptr<Entity> character);
    Level& remove_team_member(size_t team_ind, std::shared_ptr<Entity> character);
    Level& remove_team_member(std::uint32_t id);

    Level& remove_item(std::pair<size_t, size_t> coords, std::uint32_t id_item);
    Level& add_item(std::pair<size_t, size_t> coords, std::uint32_t id_item);

    Level& add_inventory_item(std::uint32_t id_item, std::uint32_t id_character);
    Level& remove_inventory_item(std::uint32_t id_item, std::uint32_t id_character);

};


#endif //INC_3_LEVEL_H
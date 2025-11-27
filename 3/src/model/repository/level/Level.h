//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_LEVEL_H
#define INC_3_LEVEL_H

#include "utility"
#include "../../entities/Entity.h"
#include "../matrix/Matrix.h"
#include "../../entities/components/Component.h"


class Level {
private:
    std::pair<std::vector<std::shared_ptr<Entity>>, std::vector<std::shared_ptr<Entity>>> teams;
    Matrix<std::shared_ptr<Entity>> tiles;
    size_t time_for_round;
    size_t current_time_left;

public:
    Level();
    Level(std::pair<std::vector<std::shared_ptr<Entity>>, std::vector<std::shared_ptr<Entity>>> teams, Matrix<Entity> tiles);


    [[nodiscard]] size_t get_width() const;
    [[nodiscard]] size_t get_height() const;
    [[nodiscard]] size_t get_time_for_round() const;
    [[nodiscard]] std::pair<std::vector<std::shared_ptr<Entity>>, std::vector<std::shared_ptr<Entity>>>& get_teams();
    [[nodiscard]] Matrix<Entity>& get_map();
    [[nodiscard]] Entity& at(size_t row, size_t col);
    [[nodiscard]] const Entity& at(size_t row, size_t col) const;
    [[nodiscard]] size_t get_current_time_left() const;

    Level& set_current_time_left()
    

    Level& add_team_member(size_t team_ind, std::shared_ptr<Entity> character);
    Level& remove_team_member(size_t team_ind, std::shared_ptr<Entity> character);
    Level& remove_team_member(std::uint32_t id);

    Level& remove_item(std::pair<size_t, size_t> coords, std::uint32_t id_item);
    Level& add_item(std::pair<size_t, size_t> coords, std::uint32_t id_item);

    Level& add_inventory_item(std::uint32_t id_item, std::uint32_t id_character);
    Level& remove_inventory_item(std::uint32_t id_item, std::uint32_t id_character);

    template<typename... Components>
    std::vector<std::shared_ptr<Entity>> query(){
        std::vector<std::shared_ptr<Entity>> result;

        auto process = [&](std::shared_ptr<Entity> e){
            if ((e->template has_component<Components>() && ...)){
                result.push_back(e)
            }
        }

        for (auto& e : teams.first){
            process(e);
        }

        for (auto& e : teams.second){
            process(e);
        }

        for (size_t r = 0; r < tiles.get_height(); r++){
            for (size_t c = 0; c < tiles.get_width(); c++){
                process(tiles[r][c])
            }
        }

        return result;
    }

    template<typename Component>
    std::shared_ptr<Component> get(std::shared_ptr<Entity> e){
        return e->template get_component<Component>();
    }

};


#endif //INC_3_LEVEL_H
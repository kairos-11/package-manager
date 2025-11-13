//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_LEVEL_H
#define INC_3_LEVEL_H

#include "Map.h"

class Level {
private:
    std::pair<std::vector<std::shared_ptr<Character>>, std::vector<std::shared_ptr<Character>>> teams;
    size_t time_for_step;
    Map map;

public:
    Level();
    Level(std::pair<std::vector<std::shared_ptr<Character>>, std::vector<std::shared_ptr<Character>>> teams, Map map);


    [[nodiscard]] size_t get_width() const;
    [[nodiscard]] size_t get_height() const;
    [[nodiscard]] size_t get_time() const;
    [[nodiscard]] std::pair<std::vector<std::shared_ptr<Character>>, std::vector<std::shared_ptr<Character>>>& get_teams();
    [[nodiscard]] Map& get_map();
    [[nodiscard]] Cell& at(size_t row, size_t col);
    [[nodiscard]] const Cell& at(size_t row, size_t col) const;

    Level& add_team_member(size_t team_ind, std::shared_ptr<Character> character);
    Level& remove_team_member(size_t team_ind, std::shared_ptr<Character> character);
    Level& remove_team_member(const std::string& name);

};


#endif //INC_3_LEVEL_H
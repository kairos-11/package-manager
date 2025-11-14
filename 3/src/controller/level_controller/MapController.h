//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_MAPCONTROLLER_H
#define INC_3_MAPCONTROLLER_H

#include "../../model/level/Map.h"

class MapController {
private:
    Map& map;
public:
    explicit MapController(Map& map);

    bool is_cell_walkable(Character& character, size_t x, size_t y); //visibility and cell_type check
    bool is_cell_free(size_t x, size_t y);

    Cell& at(size_t x, size_t y);
    [[nodiscard]] const Cell& at(size_t x, size_t y) const;
    [[nodiscard]] const size_t get_width() const;
    [[nodiscard]] const size_t get_height() const;
    [[nodiscard]] const double get_distance(size_t x1, size_t y1, size_t x2, size_t y2) const;

    bool add_item(std::shared_ptr<Item> item, size_t x, size_t y);
    bool remove_item(std::shared_ptr<Item> item, size_t x, size_t y);
    bool remove_item(const std::string& name, size_t x, size_t y);

    bool set_character(std::shared_ptr<Character> character, size_t x, size_t y);
    bool remove_character(std::shared_ptr<Character> character, size_t x, size_t y);

};


#endif //INC_3_MAPCONTROLLER_H
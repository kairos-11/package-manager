//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_CELL_H
#define INC_3_CELL_H

#include <vector>

#include "../item/Item.h"
#include "../character/Character.h"
#include "CellType.h"

class Cell {
private:
    std::pair<size_t, size_t> pos;
    CellType type = CellType::Floor;
    std::vector<std::shared_ptr<Item>> items;
    std::shared_ptr<Character> character;
public:
    Cell(std::pair<size_t, size_t> pos, CellType type, std::vector<std::shared_ptr<Item>> items);

    [[nodiscard]] std::pair<size_t, size_t> get_pos() const;
    [[nodiscard]] CellType get_type() const;
    [[nodiscard]] std::vector<std::shared_ptr<Item>> get_items() const;
    [[nodiscard]] std::shared_ptr<Character> get_character() const;

    Cell& set_pos(std::pair<size_t, size_t> pos);
    Cell& set_type(CellType type);
    Cell& set_items(std::vector<std::shared_ptr<Item>> items);
    Cell& set_character(std::shared_ptr<Character> character);

    Cell& add_item(std::shared_ptr<Item> item);
    Cell& remove_item(std::shared_ptr<Item> item);
    Cell& remove_item(const std::string& name);
};

#endif //INC_3_CELL_H
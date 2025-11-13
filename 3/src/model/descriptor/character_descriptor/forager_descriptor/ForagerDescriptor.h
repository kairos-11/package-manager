//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_FORAGER_H
#define INC_3_FORAGER_H

#include "../CharacterDescriptor.h"
#include "../../item_descriptor/ItemDescriptor.h"
#include <map>
#include <memory>

class ForagerDescriptor final : public CharacterDescriptor {
public:
    std::map<size_t, std::shared_ptr<ItemDescriptor>> inventory;

    [[nodiscard]] CharacterType get_type() const override {return CharacterType::FORAGER;}
    class Builder;
};


#endif //INC_3_FORAGER_H
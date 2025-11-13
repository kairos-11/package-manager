//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_ITEMFACTORY_H
#define INC_3_ITEMFACTORY_H

#include <functional>

#include "../item_controller/ItemController.h"
#include "FactoryTypes.h"


class ItemFactory {
public:
    struct Bundle {
        std::shared_ptr<Item> item;
        std::unique_ptr<ItemController> controller;
    };

    using Creator = std::function<Bundle()>;

    static void registerCreator(ItemType type, Creator creator);
    static Bundle create(ItemType type);
    static Bundle createFromDescriptor(const ItemDescriptor& desc);

private:
    static std::unordered_map<ItemType, Creator>& getRegistry();
};

#endif //INC_3_ITEMFACTORY_H
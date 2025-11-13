//
// Created by kairos on 11/13/25.
//

#include "ItemFactory.h"
#include "../../model/descriptor/item_descriptor/ItemDescriptor.h"

std::unordered_map<ItemType, ItemFactory::Creator>& ItemFactory::getRegistry() {
    static std::unordered_map<ItemType, Creator> registry;
    return registry;
}

void ItemFactory::registerCreator(ItemType type, Creator creator) {
    getRegistry()[type] = std::move(creator);
}

ItemFactory::Bundle ItemFactory::create(ItemType type) {
    auto& reg = getRegistry();
    auto it = reg.find(type);
    if (it == reg.end()) {
        throw std::runtime_error("Item type not registered");
    }
    return it->second();
}

ItemFactory::Bundle ItemFactory::createFromDescriptor(const ItemDescriptor& desc) {
    auto bundle = create(desc.get_type());

    bundle.item->set_name(desc.name);
    bundle.item->set_weight(desc.weight);

    return bundle;
}
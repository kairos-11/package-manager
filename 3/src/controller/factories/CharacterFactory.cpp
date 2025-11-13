//
// Created by kairos on 11/13/25.
//

#include "CharacterFactory.h"

std::unordered_map<CharacterType, CharacterFactory::Creator>& CharacterFactory::getRegistry() {
    static std::unordered_map<CharacterType, Creator> registry;
    return registry;
}

void CharacterFactory::registerCreator(CharacterType type, Creator creator) {
    getRegistry()[type] = std::move(creator);
}

CharacterFactory::Bundle CharacterFactory::create(CharacterType type, Map& map) {
    auto& reg = getRegistry();
    auto it = reg.find(type);
    if (it == reg.end()) {
        throw std::runtime_error("Character type not registered: " + std::to_string(static_cast<int>(type)));
    }
    return it->second(map);
}

CharacterFactory::Bundle CharacterFactory::createFromDescriptor(const CharacterDescriptor& desc, Map& map) {
    auto bundle = create(desc.get_type(), map);

    // === Применяем общие поля ===
    bundle.character->set_name(desc.name);
    bundle.character->set_max_health(desc.max_health);
    bundle.character->set_health(desc.health);
    bundle.character->set_max_time(desc.max_time);
    bundle.character->set_time(desc.time);
    bundle.character->set_time_per_step(desc.time_per_step);
    bundle.character->set_view_radius(desc.view_radius);

    return bundle;
}
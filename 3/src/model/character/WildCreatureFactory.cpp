//
// Created by kairos on 11/13/25.
//

#include "WildCreature.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/WildCreatureController.h"

namespace {
    struct WildCreatureRegistrar {
        WildCreatureRegistrar() {
            CharacterFactory::registerCreator(CharacterType::WILD_CREATURE, [](Map& map) -> CharacterFactory::Bundle {
                auto character = std::make_shared<WildCreature>(nullptr, std::make_pair(0, 0));
                auto controller = std::make_unique<WildCreatureController>(map);
                return { character, std::move(controller) };
            });
        }
    };
    [[maybe_unused]] static WildCreatureRegistrar registrar;
}
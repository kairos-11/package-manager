//
// Created by kairos on 11/13/25.
//

#include "WildCreature.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/WildCreatureController.h"

namespace {
    struct WildCreatureRegistrar {
        WildCreatureRegistrar() {
            CharacterFactory::registerCreator(CharacterType::WILD_CREATURE, []() -> CharacterFactory::Bundle {
                const auto character = std::make_shared<WildCreature>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<WildCreatureController> controller;
                if (!controller) {
                    controller = std::make_shared<WildCreatureController>();
                }
                return { character, controller };
            });
        }
    };
    [[maybe_unused]] static WildCreatureRegistrar registrar;
}
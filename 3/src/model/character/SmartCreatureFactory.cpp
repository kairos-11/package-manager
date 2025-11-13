//
// Created by kairos on 11/13/25.
//

#include "SmartCreature.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/SmartCreatureController.h"

namespace {
    struct SmartCreatureRegistrar {
        SmartCreatureRegistrar() {
            CharacterFactory::registerCreator(CharacterType::SMART_CREATURE, [](Map& map) -> CharacterFactory::Bundle {
                auto character = std::make_shared<SmartCreature>(nullptr, std::make_pair(0, 0));
                auto controller = std::make_unique<SmartCreatureController>(map);
                return { character, std::move(controller) };
            });
        }
    };
    [[maybe_unused]] static SmartCreatureRegistrar registrar;
}
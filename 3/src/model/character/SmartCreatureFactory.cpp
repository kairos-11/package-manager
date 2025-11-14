//
// Created by kairos on 11/13/25.
//

#include "SmartCreature.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/SmartCreatureController.h"

namespace {
    struct SmartCreatureRegistrar {
        SmartCreatureRegistrar() {
            CharacterFactory::registerCreator(CharacterType::SMART_CREATURE, []() -> CharacterFactory::Bundle {
                const auto character = std::make_shared<SmartCreature>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<SmartCreatureController> controller;
                if (!controller) {
                    controller = std::make_shared<SmartCreatureController>();
                }
                return { character, controller };
            });
        }
    };
    [[maybe_unused]] static SmartCreatureRegistrar registrar;
}
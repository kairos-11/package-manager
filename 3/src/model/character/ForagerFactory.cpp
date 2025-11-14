//
// Created by kairos on 11/13/25.
//

#include "Forager.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/ForagerController.h"

namespace {
    struct ForagerRegistrar {
        ForagerRegistrar() {
            CharacterFactory::registerCreator(CharacterType::FORAGER, []() -> CharacterFactory::Bundle {
                const auto character = std::make_shared<Forager>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<ForagerController> controller;
                if (!controller) {
                    controller = std::make_shared<ForagerController>();
                }
                return { character, controller };
            });
        }
    };
    [[maybe_unused]] static ForagerRegistrar registrar;
}
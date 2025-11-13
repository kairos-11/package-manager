//
// Created by kairos on 11/13/25.
//

#include "Forager.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/ForagerController.h"

namespace {
    struct ForagerRegistrar {
        ForagerRegistrar() {
            CharacterFactory::registerCreator(CharacterType::FORAGER, [](Map& map) -> CharacterFactory::Bundle {
                auto character = std::make_shared<Forager>(nullptr, std::make_pair(0, 0));
                auto controller = std::make_unique<ForagerController>(map);
                return { character, std::move(controller) };
            });
        }
    };
    [[maybe_unused]] static ForagerRegistrar registrar;
}
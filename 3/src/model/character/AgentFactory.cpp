//
// Created by kairos on 11/13/25.
//

#include "Agent.h"
#include "../../controller/factories/CharacterFactory.h"
#include "../../controller/character_controller/AgentController.h"

namespace {
    struct AgentRegistrar {
        AgentRegistrar() {
            CharacterFactory::registerCreator(CharacterType::AGENT, []() -> CharacterFactory::Bundle {
                const auto character = std::make_shared<Agent>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<AgentController> controller;
                if (!controller) {
                    controller = std::make_shared<AgentController>();
                }
                return { character, controller };
            });
        }
    };
    [[maybe_unused]] static AgentRegistrar registrar;
}
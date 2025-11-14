//
// Created by kairos on 11/13/25.
//

#include "../../controller/item_controller/AmmoContainerController.h"
#include "AmmoContainer.h"
#include "../../controller/factories/ItemFactory.h"

namespace {
    struct AmmoContainerRegistrar {
        AmmoContainerRegistrar() {
            ItemFactory::registerCreator(ItemType::AMMO_CONTAINER, []() -> ItemFactory::Bundle {
                auto item = std::make_shared<AmmoContainer>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<AmmoContainerController> controller;
                if (!controller)
                    controller = std::make_shared<AmmoContainerController>();
                return { item, controller };
            });
        }
    };
    [[maybe_unused]] static AmmoContainerRegistrar registrar;
}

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
                auto controller = std::make_unique<AmmoContainerController>();
                return { item, std::move(controller) };
            });
        }
    };
    [[maybe_unused]] static AmmoContainerRegistrar registrar;
}

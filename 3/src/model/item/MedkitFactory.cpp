//
// Created by kairos on 11/13/25.
//

#include "../../controller/item_controller/MedkitController.h"
#include "Medkit.h"
#include "../../controller/factories/ItemFactory.h"

namespace {
    struct MedkitRegistrar {
        MedkitRegistrar() {
            ItemFactory::registerCreator(ItemType::MEDKIT, []() -> ItemFactory::Bundle {
                auto item = std::make_shared<Medkit>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<MedkitController> controller;
                if (!controller)
                    controller = std::make_shared<MedkitController>();
                return { item, controller };
            });
        }
    };
    [[maybe_unused]] static MedkitRegistrar registrar;
}

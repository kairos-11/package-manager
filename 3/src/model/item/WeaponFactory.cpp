//
// Created by kairos on 11/13/25.
//

//
// Created by kairos on 11/13/25.
//

#include "../../controller/item_controller/WeaponController.h"
#include "Weapon.h"
#include "../../controller/factories/ItemFactory.h"

namespace {
    struct WeaponRegistrar {
        WeaponRegistrar() {
            ItemFactory::registerCreator(ItemType::WEAPON, []() -> ItemFactory::Bundle {
                auto item = std::make_shared<Weapon>(nullptr, std::make_pair(0, 0));
                static std::shared_ptr<WeaponController> controller;
                if (!controller)
                    controller = std::make_shared<WeaponController>();
                return { item, controller };
            });
        }
    };
    [[maybe_unused]] static WeaponRegistrar registrar;
}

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
                auto controller = std::make_unique<WeaponController>();
                return { item, std::move(controller) };
            });
        }
    };
    [[maybe_unused]] static WeaponRegistrar registrar;
}

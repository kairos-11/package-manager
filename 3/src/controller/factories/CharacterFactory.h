//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_CHARACTERFACTORY_H
#define INC_3_CHARACTERFACTORY_H

#include <functional>

#include "../character_controller/CharacterController.h"
#include "FactoryTypes.h"

class CharacterFactory {
public:
    struct Bundle {
        std::shared_ptr<Character> character;
        std::unique_ptr<CharacterController> controller;
    };

    using Creator = std::function<Bundle(Map&)>;

    static void registerCreator(CharacterType type, Creator creator);

    static Bundle create(CharacterType type, Map& map);

    static Bundle createFromDescriptor(const CharacterDescriptor& desc, Map& map);

private:
    static std::unordered_map<CharacterType, Creator>& getRegistry();
};


#endif //INC_3_CHARACTERFACTORY_H
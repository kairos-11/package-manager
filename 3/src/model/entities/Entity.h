//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_ENTITY_H
#define INC_3_ENTITY_H

#include <algorithm>
#include <memory>
#include <vector>

#include "components/Component.h"
#include <cstdint>

class Entity {
private:
    std::vector<std::unique_ptr<Component>> components;
    std::uint32_t id;
public:
    Entity();

    [[nodiscard]] std::uint32_t get_id() const { return id; };

    template<typename T, typename... Args>
    T& add_component(Args&&... args) {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        T* ptr = component.get();
        components.emplace_back(std::move(component));
        return *ptr;
    }

    template<typename T>
    bool remove_component() {
        auto it = std::find_if(components.begin(), components.end(),
            [](const std::unique_ptr<Component>& component) {
                return dynamic_cast<T*>(component.get()) != nullptr;
            });
        if (it != components.end()) {
            components.erase(it);
            return true;
        }
        return false;
    }

    template<typename T>
    std::shared_ptr<T> get_component() {
        for (auto& component : components) {
            T* ptr = dynamic_cast<T*>(component.get());
            if (ptr != nullptr) {
                return ptr;
            }
        }
        return nullptr;
    }

    template<typename T>
    bool has_component() {
        return const_cast<Entity*>(this)->get_component<T>();
    }
};

#endif //INC_3_ENTITY_H
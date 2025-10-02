//
// Created by kairos on 10/2/25.
//

#include "Container.h"
#include <stdexcept>
#include <format>
#include <ios>
#include <iostream>


Container::Container(const double weight, const double volume):
        name("unknown"),
        weight(weight),
        volume(volume),
        maxVolume(volume),
        category(CargoCategory::Hazardous) {

        if (isWeightZero() && isVolumeZero()) {
                category = CargoCategory::Empty;
        } else if (weight < 0) {
                throw std::invalid_argument("weight must be positive");
        } else if (volume < 0) {
                throw std::invalid_argument("volume must be positive");
        } else if (isWeightZero() || isVolumeZero()){
                throw std::invalid_argument("weight and volume must be both zeros or both not zeros");
        }
}

Container::Container(const std::string& name, const double weight, const double volume, const double maxVolume, const CargoCategory category):
        name(name),
        weight(weight),
        volume(volume),
        maxVolume(maxVolume),
        category(category) {

        if (isMaxVolumeZero()) {
                throw std::invalid_argument("maxVolume must be nonzero");
        } else if (weight < 0) {
                throw std::invalid_argument("weight must be positive");
        } else if (volume < 0) {
                throw std::invalid_argument("volume must be positive");
        } else if ((isWeightZero() || isVolumeZero()) && !(isWeightZero() && isVolumeZero())) {
                throw std::invalid_argument("weight and volume must be both zeros or both not zeros");
        } else if (name.empty()) {
                throw std::invalid_argument("empty name string");
        }
}

std::ostream &Container::print(std::ostream &os) {
        os << std::format("name: {}\nmax volume: {}\nloaded volume: {}\nweight: {}\ncargo category: {}",
                name, maxVolume, volume, weight, static_cast<int>(category));
        return os;
}


double Container::getDensity() const {
        if (isVolumeZero()) {
                return 0.0;
        }
        return weight / volume;
}
Container& Container::setName(const std::string& name) {
        if (name.empty()) {
                throw std::invalid_argument("empty name string");
        }
        this->name = name;
        return *this;
}

Container& Container::setWeight(const double weight) {
        if (weight < 0) {
                throw std::invalid_argument("weight must be positive");
        }
        this->weight = weight;
        if (isWeightZero()) {
                category = CargoCategory::Empty;
        }
        return *this;
}

Container& Container::setVolume(const double volume) {
        if (volume < 0) {
                throw std::invalid_argument("volume must be positive");
        } else if (volume > maxVolume) {
                throw std::invalid_argument("volume must be less than max volume");
        }
        this->volume = volume;
        if (isVolumeZero()) {
                category = CargoCategory::Empty;
        }
        return *this;
}

Container& Container::setMaxVolume(const double maxVolume) {
        if (maxVolume < 0) {
                throw std::invalid_argument("maxVolume must be positive");
        }
        this->maxVolume = maxVolume;
        return *this;
}

Container& Container::setCategory(const CargoCategory category) {
        this->category = category;

        return *this;
}

double Container::reloadWeight(Container &other, double weight) {
        if (this->category != other.getCategory() && other.category != CargoCategory::Empty) {
                throw std::invalid_argument("u can reload a cargo to a container with the same category and the same name");
        } else if (weight < 0) {
                throw std::invalid_argument("given weight must be positive");
        } else if (this->category == CargoCategory::Hazardous) {
                throw std::invalid_argument("u can reload only non hazardous cargos");
        } else if (this->name != other.getName()) {
                throw std::invalid_argument("u can reload a cargo to a container with the same category and the same name");
        } else if (other.getVolume() == other.getMaxVolume()) {
                throw std::invalid_argument("second container is already full");
        } else if (this->weight < weight) {
                throw std::invalid_argument("rest weight after operation must be non negative");
        }

        const double density = getDensity();
        const double free_volume = other.getMaxVolume() - other.getVolume();
        const double delta = (free_volume * density < weight) ? free_volume * density : weight;
        this->weight -= delta;
        this->volume -= delta / density;
        other.setWeight(other.getWeight() + delta);
        other.setVolume(other.getVolume() - delta/density);

        return this->weight;
}

double Container::addWeight(const double weight) {
        if (weight < 0) {
                throw std::invalid_argument("weight must be positive");
        } else if (volume == maxVolume) {
                throw std::invalid_argument("container is already full");
        }
        const double density = getDensity() == 0 ? 1 : getDensity();
        const double delta_volume = maxVolume >= volume + weight / density ? weight / density : maxVolume - volume;

        if (category == CargoCategory::Empty) {
                category = CargoCategory::Hazardous;
        }

        this->weight += delta_volume * density;
        volume += delta_volume;


        return this->weight;
}

Container& operator>>(Container& from, Container& to) {
        if (from.category != to.getCategory() && to.category != CargoCategory::Empty) {
                throw std::invalid_argument("u can reload a cargo to a container with the same category and the same name");
        } else if (from.category == CargoCategory::Hazardous) {
                throw std::invalid_argument("u can reload only non hazardous cargos");
        } else if (from.name != to.getName()) {
                throw std::invalid_argument("u can reload a cargo to a container with the same category and the same name");
        } else if (to.getVolume() == to.getMaxVolume()) {
                throw std::invalid_argument("second container is already full");
        } else if (from.isWeightZero()) {
                throw std::invalid_argument("first container is empty");
        }
        const double density = from.getDensity();
        std::cout << density << std::endl;
        const double free_volume = to.getMaxVolume() - to.getVolume();
        std::cout << free_volume << std::endl;
        const double delta = (free_volume * density < from.getWeight()) ? free_volume * density : from.getWeight();
        std::cout << delta << std::endl;
        from.setWeight(from.getWeight() - delta);
        std::cout << from.getWeight() << std::endl;
        std::cout << from.getVolume() - delta / density << std::endl;
        std::cout << from.getVolume()<< std::endl;
        from.setVolume(from.getVolume() - delta / density);
        to.setWeight(to.getWeight() + delta);
        to.setVolume(to.getVolume() + delta/density);

        return to;
}

std::istream &operator>>(std::istream &is, Container &container) {
        std::string name;
        double weight, volume, maxVolume;
        int categoryInt;

        if (!(is >> name >> weight >> volume >> maxVolume >> categoryInt)) {
                is.setstate(std::ios::failbit);
                return is;
        }

        if (weight < 0 || volume < 0 || maxVolume < 0) {
                is.setstate(std::ios::failbit);
                return is;
        }
        try {
                container.setName(name);
                container.setMaxVolume(maxVolume);
                container.setWeight(weight);
                container.setVolume(volume);
                container.setCategory(static_cast<CargoCategory>(categoryInt));
        } catch (...) {
                is.setstate(std::ios::failbit);
        }
        return is;
}

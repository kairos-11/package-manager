//
// Created by kairos on 10/2/25.
//

#ifndef INC_2_CONTAINER_H
#define INC_2_CONTAINER_H

#include <string>
#include <cmath>
#include "CargoCategory.h"

class Container {
private:
    std::string name;
    double weight;
    double volume;
    double maxVolume;
    CargoCategory category;
public:
    Container(): name("unknown"), weight(0.0), volume(0.0), maxVolume(0.0), category(CargoCategory::Empty) {}

    explicit Container(double weight, double volume);

    Container(const std::string& name, double weight, double volume, double maxVolume, CargoCategory category);

    std::ostream& print(std::ostream& os) ;

    bool isWeightZero() const { return std::abs(weight) < std::numeric_limits<double>::epsilon(); };
    bool isVolumeZero() const { return std::abs(volume) < std::numeric_limits<double>::epsilon(); };
    bool isMaxVolumeZero() const { return std::abs(maxVolume) < std::numeric_limits<double>::epsilon(); };

    std::string getName() const { return name; }

    double getWeight() const { return weight; }

    double getVolume() const { return volume; }

    double getMaxVolume() const { return maxVolume; }

    CargoCategory getCategory() const { return category; }

    double getDensity() const;

    Container &setName(const std::string& name);

    Container &setWeight(double weight);

    Container &setVolume(double volume);

    Container &setMaxVolume(double maxVolume);

    Container &setCategory(CargoCategory category);

    double reloadWeight(Container& other, double weight);

    double addWeight(double weight);

    friend std::istream& operator>>(std::istream& is, Container& container);

    friend Container& operator>>(Container& from, Container& to);
};


#endif //INC_2_CONTAINER_H
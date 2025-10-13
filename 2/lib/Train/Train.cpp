//
// Created by kairos on 10/11/25.
//

#include "Train.h"

#include <algorithm>
#include <stdexcept>
#include <format>
#include <numeric>
#include <iomanip>
#include <map>
#include <ranges>

Train::Train(): maxTrainWeight(0), maxCargoVolume(0){}

Train::Train(const double maxTrainWeight, const double maxCargoVolume):
        maxTrainWeight(maxTrainWeight),
        maxCargoVolume(maxCargoVolume){}

Train::Train(const Container &container, const double maxTrainWeight, const double maxCargoVolume):
        maxTrainWeight(maxTrainWeight),
        maxCargoVolume(maxCargoVolume) {

        if (maxTrainWeight < 0 || maxCargoVolume < 0) {
                throw std::invalid_argument("maxTrainWeight and maxCargoVolume must be non-negative");
        }

        if (container.getWeight() > maxTrainWeight) {
                throw std::invalid_argument("container's weight cannot be larger than maxTrainWeight");
        }

        if (container.getVolume() > maxCargoVolume) {
                throw std::invalid_argument("container's volume cannot be larger than maxCargoVolume");
        }

        train.push_back(container);
}

Train::Train(const MyVector<Container> &containers, const double maxTrainWeight, const double maxCargoVolume):
        maxTrainWeight(maxTrainWeight),
        maxCargoVolume(maxCargoVolume) {

        if (maxTrainWeight < 0 || maxCargoVolume < 0) {
                throw std::invalid_argument("maxTrainWeight and maxCargoVolume must be nonnegative");
        }

        if (std::accumulate(
                containers.begin(), containers.end(), 0.0, [](const double sum, const Container& c)
                { return sum + c.getWeight(); }) > maxTrainWeight) {
                throw std::invalid_argument("sumWeight of given containers cannot be larger than maxTrainWeight");
        }
        std::ranges::for_each(containers, [&maxCargoVolume](const Container& c) {
            if (c.getVolume() > maxCargoVolume)
                throw std::invalid_argument("container's volume cannot be larger than maxCargoVolume");
        });
        train = containers;
}

Train::Train(const Train &other) {
        maxCargoVolume = other.maxCargoVolume;
        maxTrainWeight = other.maxTrainWeight;
        train = other.train;
}

Train::Train(Train&& other) noexcept:
        train(std::move(other.train)),
        maxTrainWeight(other.maxTrainWeight),
        maxCargoVolume(other.maxCargoVolume){

        other.maxTrainWeight = 0.0;
        other.maxCargoVolume = 0.0;
}

Train::~Train() = default;


std::ostream& Train::print(std::ostream& os) const {
        os << std::format("=== Train Info ===\n");
        os << std::format("Max train weight: {:.2f}\n", maxTrainWeight);
        os << std::format("Max cargo volume per container: {:.2f}\n", maxCargoVolume);
        os << std::format("Total containers: {}\n", static_cast<int>(train.size()));
        os << std::format("Total weight: {:.2f}\n", getSumWeight());
        os << std::format("Center of mass: {:.2f}\n", getMassCenter());
        os << "Containers:\n";

        for (size_t i = 0; i < train.size(); ++i) {
                os << std::format("[{}] ", i);
                train[i].print(os);
                os << "\n";
        }

        return os;
}

std::ostream& operator<<(std::ostream& os, const Train& train) {
        return train.print(os);
}

Container &Train::operator[](const size_t index) {
        if (index >= train.size())
                throw std::out_of_range("index out of range");
        return train[index];
}

const Container &Train::operator[](const size_t index) const {
        if (index >= train.size())
                throw std::out_of_range("index out of range");
        return train[index];
}

Train& Train::operator+=(const Container& container) {
        if (container.getWeight() + getSumWeight() > maxTrainWeight) {
                throw std::invalid_argument("result weight cannot be larger than maxTrainWeight");
        }
        if (container.getVolume() > maxCargoVolume) {
                throw std::invalid_argument("container's volume cannot be larger than maxCargoVolume");
        }

        train.push_back(container);

        return *this;
}

Train& Train::operator=(const Train& other) {
        if (this == &other)
                return *this;

        maxTrainWeight = other.maxTrainWeight;
        maxCargoVolume = other.maxCargoVolume;
        train = other.train;

        return *this;
}

Train& Train::operator=(Train&& other) noexcept {
        if (this != &other) {
                maxTrainWeight = other.maxTrainWeight;
                maxCargoVolume = other.maxCargoVolume;
                train = std::move(other.train);

                other.maxTrainWeight = 0.0;
                other.maxCargoVolume = 0.0;
        }
        return *this;
}

Train &Train::remove(const size_t index) {
        if (index >= train.size())
                throw std::invalid_argument("index out of range");
        train.erase(train.begin() + index);
        return *this;
}

double Train::getMaxTrainWeight() const {
        return maxTrainWeight;
}

double Train::getMaxCargoVolume() const {
        return maxCargoVolume;
}

size_t Train::getContainersCount() const {
        return train.size();
}

double Train::getSumWeight() const {
        return std::accumulate(
                train.begin(), train.end(), 0.0, [](const double sum, const Container& c)
                { return sum + c.getWeight(); });
}

double Train::getMassCenter() const {
        if (train.empty()){
                throw std::invalid_argument("Train does not have any containers");
        }
        double numerator = 0.0;
        for (size_t i = 0; i < train.size(); ++i) {
                numerator += train[i].getWeight() * (static_cast<double>(i) + 0.5);
        }
        const double denominator = getSumWeight();
        if (denominator == 0.0) {
                return static_cast<double>(train.size()) / 2.0;
        }
        return numerator / denominator;
}

Train& Train::setMaxTrainWeight(const double maxTrainWeight) {
        if (maxTrainWeight < 0)
                throw std::invalid_argument("maxTrainWeight cannot be negative");
        if (maxTrainWeight < getSumWeight())
                throw std::invalid_argument("total weight cannot be larger than maxTrainWeight");
        this->maxTrainWeight = maxTrainWeight;
        return *this;
}

Train& Train::setMaxCargoVolume(double maxCargoVolume) {
        if (maxCargoVolume < 0)
                throw std::invalid_argument("maxCargoVolume cannot be negative");
        std::ranges::for_each(train, [&maxCargoVolume](const Container& c) {
                if (c.getVolume() > maxCargoVolume)
                        throw std::invalid_argument("container's volume cannot be larger than maxCargoVolume");
        });

        this->maxCargoVolume = maxCargoVolume;
        return *this;
}

Train& Train::minimizeTrain() {
        std::map<std::pair<CargoCategory, std::string>,MyVector<Container*>> groups;

        for (auto& c : train) {
                if (c.getCategory() == CargoCategory::Hazardous) continue;
                groups[{c.getCategory(), c.getName()}].push_back(&c);
        }

        for (auto &group: groups | std::views::values) {
                std::ranges::sort(group, [](const Container* a, const Container* b) {
                    const double freeA = a->getMaxVolume() - a->getVolume();
                    const double freeB = b->getMaxVolume() - b->getVolume();
                    return freeA > freeB;
                });

                for (size_t i = group.size(); i-- > 0;) {
                        Container* from = group[i];
                        if (from->isWeightZero() || from->isVolumeZero()) continue;

                        for (size_t j = 0; j < i; ++j) {
                                Container* to = group[j];
                                if (to->getVolume() >= to->getMaxVolume()) continue;

                                try {
                                        *from >> *to;
                                        if (from->isWeightZero()) break;
                                } catch (const std::invalid_argument&){}
                        }
                }
        }

        const auto new_end = std::ranges::remove_if(train,
                                                    [](const Container& c) {
                                                            return c.isWeightZero() && c.isVolumeZero();
                                                    }).begin();
        train.erase(new_end, train.end());

        return *this;
}

Train& Train::ensureSafety() {
        MyVector<Container> result;
        MyVector<Container*> safe, hazard;

        for (auto& container : train) {
                if (container.getCategory() == CargoCategory::Hazardous)
                        hazard.push_back(&container);
                else
                        safe.push_back(&container);
        }

        if (hazard.empty()) return *this;

        result.reserve(train.size() + hazard.size() * 2);

        result.push_back(std::move(*hazard[0]));

        for (size_t i = 1; i < hazard.size(); ++i) {
                if (safe.size() >= 2) {
                        result.push_back(std::move(*safe[0]));
                        result.push_back(std::move(*safe[1]));
                        safe.erase(safe.begin(), safe.begin() + 2);
                } else if (safe.size() == 1) {
                        result.push_back(std::move(*safe[0]));
                        result.push_back(std::move(Container(0.0, 0.0)));
                        safe.clear();
                } else {
                        result.push_back(std::move(Container(0.0, 0.0)));
                        result.push_back(std::move(Container(0.0, 0.0)));
                }
                result.push_back(std::move(*hazard[i]));
        }

        for (const auto& container : safe) {
                result.push_back(std::move(*container));
        }

        train = result;
        return *this;
}

std::istream& operator>>(std::istream& is, Train& train) {
    double maxTrainWeight, maxCargoVolume;
    int containers_cnt;

    if (!(is >> maxTrainWeight >> maxCargoVolume >> containers_cnt)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    if (maxTrainWeight < 0 || maxCargoVolume < 0 || containers_cnt < 0) {
        is.setstate(std::ios::failbit);
        return is;
    }

    MyVector<Container> containers;
    containers.reserve(containers_cnt);

    for (int i = 0; i < containers_cnt; ++i) {
        Container c;
        if (!(is >> c)) {
            is.setstate(std::ios::failbit);
            return is;
        }
        containers.push_back(c);
    }

    try {
        Train temp(containers, maxTrainWeight, maxCargoVolume);
        train = std::move(temp);
    } catch (...) {
        is.setstate(std::ios::failbit);
    }

    return is;
}

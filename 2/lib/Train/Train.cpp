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
#include <vector>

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

static bool canMergeContainers(const Container& target, const Container& donor) {
    if (target.getCategory() == CargoCategory::Empty) return true;
    if (target.getCategory() == CargoCategory::Hazardous || donor.getCategory() == CargoCategory::Hazardous) {
        return donor.getCategory() == CargoCategory::Empty;
    }
    if (target.getCategory() != donor.getCategory()) return false;

    return target.getName() == donor.getName();

}

Train& Train::minimizeTrain() {

    if (train.empty()) return *this;

    for (size_t i = 0; i < train.size(); ++i) {
        Container& target = train[i];
        if (target.getVolume() >= target.getMaxVolume()) continue;

        for (size_t j = i + 1; j < train.size(); ++j) {
            Container& donor = train[j];

            if (donor.isWeightZero() || donor.isVolumeZero()) continue;

            if (!canMergeContainers(target, donor)) continue;

            const double availableVolume = std::max(0.0, target.getMaxVolume() - target.getVolume());
            if (availableVolume <= 0.0) break;

            const double donorDensity = donor.getDensity();
            if (donorDensity <= 0.0) continue;

            double maxMassByVolume = availableVolume * donorDensity;
            double donorMass = donor.getWeight();

            const double massToMove = std::min(maxMassByVolume, donorMass);

            if (massToMove <= 0.0) continue;

            try {
                donor.reloadWeight(target, massToMove);
            } catch (const std::exception& e) {
                continue;
            }

            if (target.getVolume() >= target.getMaxVolume() - std::numeric_limits<double>::epsilon()) {
                break;
            }
        }
    }


    Container* begin_ptr = train.begin();
    Container* end_ptr = train.end();

    Container* new_end = std::stable_partition(begin_ptr, end_ptr, [](const Container& c){
        return !c.isWeightZero() && !c.isVolumeZero();
    });

    if (new_end != end_ptr) {
        train.erase(new_end, end_ptr);
    }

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

//
// Created by kairos on 10/11/25.
//

#ifndef LAB2_TRAIN_H
#define LAB2_TRAIN_H

#include "../Vector/MyVector.h"
#include "../Container/Container.h"


class Train {
private:
    MyVector<Container> train;
    double maxTrainWeight;
    double maxCargoVolume;
public:
    Train();

    explicit Train(double maxTrainWeight, double maxCargoVolume);

    Train(const Container& container, double maxTrainWeight, double maxCargoVolume);

    Train(const MyVector<Container>& containers, double maxTrainWeight, double maxCargoVolume);

    Train(const Train& other);

    Train(Train&& other) noexcept;

    ~Train();

    std::ostream &print(std::ostream &os) const;

    friend std::ostream& operator<<(std::ostream& os, const Train& train);
    friend std::istream& operator>>(std::istream& is, Train& train);

    Train& operator+=(const Container& container);

    Train& operator=(const Train& other);
    Train& operator=(Train&& other) noexcept;

    Container& operator[](size_t index);

    const Container& operator[](size_t index) const;

    Train& remove(long unsigned index);

    double getMaxTrainWeight() const;
    double getMaxCargoVolume() const;

    size_t getContainersCount() const;

    double getSumWeight() const;

    double getMassCenter() const;

    Train& setMaxTrainWeight(double maxTrainWeight);
    Train& setMaxCargoVolume(double maxCargoVolume);

    Train& minimizeTrain();

    Train& ensureSafety();
};


#endif //LAB2_TRAIN_H
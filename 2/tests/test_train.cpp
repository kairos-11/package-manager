//
// Created by kairos on 10/12/25.
//

#include "Container/Container.h"
#include <gtest/gtest.h>
#include "Train/Train.h"
#include <sstream>
#include <stdexcept>


// Вспомогательная функция для сравнения double
bool DoubleNear(const double a, const double b, const double eps = 1e-6) {
    return std::abs(a - b) < eps;
}

// ТЕСТЫ КОНСТРУКТОРОВ
TEST(TrainConstructorTest, DefaultConstructor) {
    const Train train;
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 0.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 0.0);
    EXPECT_EQ(train.getContainersCount(), 0);
}

TEST(TrainConstructorTest, MaxWeightVolumeConstructor) {
    const Train train(1000.0, 50.0);
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 1000.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 50.0);
    EXPECT_EQ(train.getContainersCount(), 0);
}

TEST(TrainConstructorTest, SingleContainerConstructor_Valid) {
    const auto c = Container("Sand", 100.0, 20.0, 30.0, CargoCategory::Bulk);
    Train train(c, 200.0, 30.0);
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getName(), "Sand");
}

TEST(TrainConstructorTest, SingleContainerConstructor_InvalidWeight) {
    const auto c = Container("Sand", 150.0, 20.0, 30.0, CargoCategory::Bulk);
    EXPECT_THROW(Train(c, 100.0, 30.0), std::invalid_argument);
}

TEST(TrainConstructorTest, SingleContainerConstructor_NegativeWeight) {
    const auto c = Container("Sand", 150.0, 20.0, 30.0, CargoCategory::Bulk);
    EXPECT_THROW(Train(c, -100.0, 30.0), std::invalid_argument);
}

TEST(TrainConstructorTest, SingleContainerConstructor_NegativeVolume) {
    const auto c = Container("Sand", 150.0, 20.0, 30.0, CargoCategory::Bulk);
    EXPECT_THROW(Train(c, 100.0, -30.0), std::invalid_argument);
}

TEST(TrainConstructorTest, SingleContainerConstructor_InvalidVolume) {
    const auto c = Container("Sand", 100.0, 40.0, 40.0, CargoCategory::Bulk);
    EXPECT_THROW(Train(c, 200.0, 30.0), std::invalid_argument);
}

TEST(TrainConstructorTest, VectorConstructor_Valid) {
    MyVector<Container> containers;
    containers.push_back(Container("A", 50.0, 10.0, 20.0, CargoCategory::Pieces));
    containers.push_back(Container("B", 30.0, 15.0, 20.0, CargoCategory::Bulk));
    const Train train(containers, 100.0, 20.0);
    EXPECT_EQ(train.getContainersCount(), 2);
}

TEST(TrainConstructorTest, VectorConstructor_TotalWeightExceeds) {
    MyVector<Container> containers;
    containers.push_back(Container("A", 60.0, 10.0, 20.0, CargoCategory::Pieces));
    containers.push_back(Container("B", 50.0, 15.0, 20.0, CargoCategory::Bulk));
    EXPECT_THROW(Train(containers, 100.0, 20.0), std::invalid_argument);
}

TEST(TrainConstructorTest, VectorConstructor_NegativeWeight) {
    MyVector<Container> containers;
    containers.push_back(Container("A", 60.0, 10.0, 20.0, CargoCategory::Pieces));
    containers.push_back(Container("B", 50.0, 15.0, 20.0, CargoCategory::Bulk));
    EXPECT_THROW(Train(containers, -100.0, 20.0), std::invalid_argument);
}

TEST(TrainConstructorTest, VectorConstructor_NegativeVolume) {
    MyVector<Container> containers;
    containers.push_back(Container("A", 60.0, 10.0, 20.0, CargoCategory::Pieces));
    containers.push_back(Container("B", 50.0, 15.0, 20.0, CargoCategory::Bulk));
    EXPECT_THROW(Train(containers, 100.0, -20.0), std::invalid_argument);
}

TEST(TrainConstructorTest, VectorConstructor_VolumeExceeds) {
    MyVector<Container> containers;
    containers.push_back(Container("A", 50.0, 25.0, 25.0, CargoCategory::Pieces));
    EXPECT_THROW(Train(containers, 100.0, 20.0), std::invalid_argument);
}

// ТЕСТЫ ОПЕРАТОРОВ
TEST(TrainOperatorTest, IndexOperator) {
    Train train(100.0, 20.0);
    train += Container("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    EXPECT_EQ(train[0].getName(), "Test");
    EXPECT_THROW(train[1], std::out_of_range);
}

TEST(TrainOperatorTest, ConstIndexOperatore) {
    const auto container = Container("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    const Train train(container, 100.0, 20.0);
    EXPECT_EQ(train[0].getName(), "Test");
    EXPECT_THROW(train[1], std::out_of_range);
}


TEST(TrainOperatorTest, PlusEquals_Valid) {
    Train train(100.0, 20.0);
    const auto c = Container("Test", 20.0, 10.0, 20.0, CargoCategory::Pieces);
    train += c;
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getName(), "Test");
}

TEST(TrainOperatorTest, PlusEquals_WeightExceeds) {
    Train train(50.0, 20.0);
    const auto c = Container("Test", 60.0, 10.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train += c, std::invalid_argument);
}

TEST(TrainOperatorTest, PlusEquals_VolumeExceeds) {
    Train train(100.0, 15.0);
    const auto c = Container("Test", 20.0, 20.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train += c, std::invalid_argument);
}

TEST(TrainOperatorTest, CopyAssignment) {
    Train train1(100.0, 20.0);
    train1 += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(50.0, 10.0);
    train2 = train1;

    train1 = train1;

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "A");
    EXPECT_EQ(train1[0].getName(), "A");
}

TEST(TrainOperatorTest, MoveAssignment) {
    Train train1(100.0, 20.0);
    train1 += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(50.0, 10.0);
    train2 = std::move(train1);

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "A");
}

// ТЕСТЫ МЕТОДОВ
TEST(TrainMethodTest, Remove_Valid) {
    Train train(100.0, 20.0);
    train += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    train += Container("B", 20.0, 10.0, 20.0, CargoCategory::Bulk);

    train.remove(0);
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getName(), "B");
}

TEST(TrainMethodTest, Remove_InvalidIndex) {
    Train train(100.0, 20.0);
    train += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.remove(5), std::invalid_argument);
}

TEST(TrainMethodTest, Remove_IndexEqualToSize) {
    Train train(100.0, 20.0);
    train += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.remove(1), std::invalid_argument);
}

TEST(TrainMethodTest, Remove_IndexGreaterThanSize) {
    Train train(100.0, 20.0);
    train += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.remove(2), std::invalid_argument);
}

TEST(TrainMethodTest, GetSumWeight) {
    Train train(100.0, 20.0);
    train += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    train += Container("B", 20.0, 10.0, 20.0, CargoCategory::Bulk);
    EXPECT_DOUBLE_EQ(train.getSumWeight(), 30.0);
}

TEST(TrainMethodTest, GetMassCenter) {
    Train train(100.0, 20.0);
    train += Container("A", 10.0, 5.0, 20.0, CargoCategory::Pieces); // позиция 0.5
    train += Container("B", 10.0, 10.0, 20.0, CargoCategory::Bulk);  // позиция 1.5

    const double center = train.getMassCenter();
    EXPECT_TRUE(DoubleNear(center, 1.0));
}

TEST(TrainMethodTest, GetMassCenter_EmptyTrain_Throws) {
    const Train train(100.0, 20.0);
    EXPECT_THROW(train.getMassCenter(), std::invalid_argument);
}

TEST(TrainMethodTest, GetMassCenter_EmptyTrain) {
    const Train train(100.0, 20.0);

    EXPECT_ANY_THROW(train.getMassCenter());
}

TEST(TrainMethodTest, GetMassCenter_NoWeightTrain) {
    Train train(100.0, 20.0);
    train += Container("A", 0.0, 0.0, 20.0, CargoCategory::Pieces);
    EXPECT_DOUBLE_EQ(train.getMassCenter(), 0.5);
}

TEST(TrainMethodTest, SetMaxTrainWeight_Valid) {
    Train train(100.0, 20.0);
    train += Container("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    train.setMaxTrainWeight(200.0);
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 200.0);
}

TEST(TrainMethodTest, SetMaxTrainWeight_TooSmall) {
    Train train(100.0, 20.0);
    train += Container("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.setMaxTrainWeight(40.0), std::invalid_argument);
}

TEST(TrainMethodTest, SetMaxTrainWeight_Negative) {
    Train train(100.0, 20.0);
    train += Container("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.setMaxTrainWeight(-40.0), std::invalid_argument);
}

TEST(TrainMethodTest, SetMaxCargoVolume_Valid) {
    Train train(100.0, 20.0);
    train += Container("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    train.setMaxCargoVolume(25.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 25.0);
}

TEST(TrainMethodTest, SetMaxCargoVolume_TooSmall) {
    Train train(100.0, 20.0);
    train += Container("A", 50.0, 15.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.setMaxCargoVolume(10.0), std::invalid_argument);
}

TEST(TrainMethodTest, SetMaxCargoVolume_Negative) {
    Train train(100.0, 20.0);
    EXPECT_THROW(train.setMaxCargoVolume(-1.0), std::invalid_argument);
}

TEST(TrainMethodTest, SetMaxCargoVolume_WithOverfilledContainer) {
    Train train(100.0, 30.0);
    train += Container("Sand", 50.0, 25.0, 30.0, CargoCategory::Bulk);
    EXPECT_THROW(train.setMaxCargoVolume(20.0), std::invalid_argument);
}

// ТЕСТЫ ЛОГИКИ

TEST(TrainMinimizeTest, MinimizeTrain_SimpleMerge) {
    Train train(100.0, 20.0);
    train += Container("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("Sand", 15.0, 7.5, 20.0, CargoCategory::Bulk);

    const size_t before = train.getContainersCount();
    train.minimizeTrain();
    const size_t after = train.getContainersCount();

    EXPECT_LT(after, before);
    EXPECT_TRUE(DoubleNear(train[0].getWeight(), 25.0));
    EXPECT_TRUE(DoubleNear(train[0].getVolume(), 12.5));
}

TEST(TrainMinimizeTest, MinimizeTrain_HazardousNotMerged) {
    Train train(100.0, 20.0);
    train += Container("Acid", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("Acid", 15.0, 7.5, 20.0, CargoCategory::Hazardous);

    const size_t before = train.getContainersCount();
    train.minimizeTrain();
    const size_t after = train.getContainersCount();

    EXPECT_EQ(after, before);
}

TEST(TrainMinimizeTest, MinimizeTrain_EmptyContainersRemoved) {
    Train train(100.0, 20.0);
    train += Container("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    Container empty;
    empty.setMaxVolume(20.0);
    train += empty;

    train.minimizeTrain();
    const size_t after = train.getContainersCount();

    EXPECT_EQ(after, 1);
    EXPECT_FALSE(train[0].isWeightZero());
}

TEST(TrainMinimizeTest, MinimizeTrain_InvalidReloadThrows) {
    Train train(100.0, 20.0);
    train += Container("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("Gravel", 15.0, 7.5, 20.0, CargoCategory::Bulk);

    Container& c = train[0];
    c.setName("DifferentName");

    train.minimizeTrain();
    EXPECT_EQ(train.getContainersCount(), 2);
}



TEST(TrainSafetyTest, EnsureSafety_NoHazardous) {
    Train train(100.0, 20.0);
    train += Container("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("Gravel", 15.0, 7.5, 20.0, CargoCategory::Pieces);

    const size_t before = train.getContainersCount();
    train.ensureSafety();
    const size_t after = train.getContainersCount();

    EXPECT_EQ(after, before);
}

TEST(TrainSafetyTest, EnsureSafety_TwoHazardousAdjacent) {
    Train train(100.0, 20.0);
    train += Container("Acid1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("Acid2", 15.0, 7.5, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_EQ(train.getContainersCount(), 4);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[1].getCategory(), CargoCategory::Empty);
    EXPECT_EQ(train[2].getCategory(), CargoCategory::Empty);
}

TEST(TrainSafetyTest, EnsureSafety_TwoHazardousWithOneSafe) {
    Train train(100.0, 20.0);
    train += Container("Acid1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("Sand", 20.0, 10.0, 20.0, CargoCategory::Bulk);
    train += Container("Acid2", 15.0, 7.5, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_EQ(train.getContainersCount(), 4);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[1].getCategory(), CargoCategory::Bulk);
    EXPECT_EQ(train[2].getCategory(), CargoCategory::Empty);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
}

TEST(TrainSafetyTest, EnsureSafety_ThreeHazardous) {
    Train train(100.0, 20.0);
    train += Container("H1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("H2", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("H3", 10.0, 5.0, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_EQ(train.getContainersCount(), 7);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[6].getCategory(), CargoCategory::Hazardous);
}

TEST(TrainSafetyTest, EnsureSafety_HazardWithManySafe) {
    Train train(200.0, 50.0);
    train += Container("H1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("S1", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("S2", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    train += Container("H2", 10.0, 5.0, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_EQ(train.getContainersCount(), 4);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[1].getCategory(), CargoCategory::Bulk);
    EXPECT_EQ(train[2].getCategory(), CargoCategory::Pieces);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
}

TEST(TrainSafetyTest, EnsureSafety_HazardNoSafeBetween) {
    Train train(200.0, 50.0);
    train += Container("H1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("H2", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("H3", 10.0, 5.0, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_GT(train.getContainersCount(), 3);

    for (size_t i = 0; i < train.getContainersCount(); ++i) {
        auto cat = train[i].getCategory();
        if (cat == CargoCategory::Hazardous) {
            continue;
        }
        EXPECT_EQ(cat, CargoCategory::Empty);
    }
}


TEST(TrainSafetyTest, EnsureSafety_RemainingSafeAddedAtEnd) {
    Train train(200.0, 50.0);
    train += Container("H1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("S1", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("S2", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("S3", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    train += Container("H2", 10.0, 5.0, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_GE(train.getContainersCount(), 5);
    EXPECT_EQ(train[train.getContainersCount() - 1].getCategory(), CargoCategory::Pieces);
}

TEST(TrainSafetyTest, EnsureSafety_HazardWithOneSafe) {
    Train train(200.0, 50.0);
    train += Container("H1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("S1", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += Container("H2", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += Container("H3", 10.0, 5.0, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    EXPECT_GT(train.getContainersCount(), 3);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
}

TEST(TrainSafetyTest, EnsureSafety_HazardOnlyOne) {
    Train train(100.0, 20.0);
    train += Container("Acid", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train.ensureSafety(); // не должно ничего менять
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
}



TEST(TrainIOTest, OutputStream) {
    Train train(100.0, 20.0);
    train += Container("Sand", 50.0, 10.0, 20.0, CargoCategory::Bulk);

    std::ostringstream oss;
    oss << train;
    std::string output = oss.str();

    EXPECT_NE(output.find("Max train weight: 100.00"), std::string::npos);
    EXPECT_NE(output.find("Total containers: 1"), std::string::npos);
    EXPECT_NE(output.find("name: Sand"), std::string::npos);
}

TEST(TrainIOTest, OperatorInput_EmptyTrain) {
    std::istringstream input("500.0 25.0 0\n");

    Train train;
    input >> train;

    EXPECT_TRUE(input.good());
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 500.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 25.0);
    EXPECT_EQ(train.getContainersCount(), 0);
}

TEST(TrainIOTest, OperatorInput_ContainerVolumeExceedsLimit) {
    std::istringstream input(
        "1000.0 30.0 1\n"
        "Sand 100.0 35.0 40.0 2\n"
    );

    Train train;
    input >> train;

    EXPECT_TRUE(input.fail());
}

TEST(TrainIOTest, OperatorInput_TotalWeightExceedsLimit) {
    std::istringstream input(
        "200.0 50.0 2\n"
        "Sand 150.0 20.0 30.0 2\n"
        "Gravel 100.0 25.0 30.0 2\n"
    );

    Train train;
    input >> train;

    EXPECT_TRUE(input.fail());
}

TEST(TrainIOTest, OperatorInput_StateUnchangedOnFailure) {
    Train original(500.0, 25.0);
    original += Container("Original", 100.0, 10.0, 20.0, CargoCategory::Bulk);

    Train train = original;

    std::istringstream input(
        "1000.0 50.0 2\n"
        "Sand 100.0 20.0 30.0 2\n"
        "Gravel abc 25.0 30.0 2\n"
    );

    input >> train;

    EXPECT_TRUE(input.fail());
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), original.getMaxTrainWeight());
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), original.getMaxCargoVolume());
    EXPECT_EQ(train.getContainersCount(), original.getContainersCount());
    if (train.getContainersCount() > 0) {
        EXPECT_EQ(train[0].getName(), original[0].getName());
    }
}

TEST(TrainIOTest, OperatorInput_NegativeValues) {
    Train original(500.0, 25.0);
    original += Container("Original", 100.0, 10.0, 20.0, CargoCategory::Bulk);

    Train train = original;

    std::istringstream input(
        "-1000.0 50.0 2\n"
    );

    input >> train;

    EXPECT_TRUE(input.fail());
}

TEST(TrainIOTest, OperatorInput_FailOnInvalidStreamState) {
    std::istringstream input("");
    input.setstate(std::ios::failbit);
    Train train;
    input >> train;
    EXPECT_TRUE(input.fail());
}

TEST(TrainIOTest, OperatorInput_FailOnEOF) {
    std::istringstream input("");
    Train train;
    input >> train;
    EXPECT_TRUE(input.fail());
}

TEST(TrainCopyMoveTest, CopyConstructor) {
    Train train1(100.0, 20.0);
    train1 += Container("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(train1);

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "Test");
}

TEST(TrainCopyMoveTest, MoveConstructor) {
    Train train1(100.0, 20.0);
    train1 += Container("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(std::move(train1));

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "Test");

}
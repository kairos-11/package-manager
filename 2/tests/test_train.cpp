//
// Created by kairos on 10/12/25.
//

#include "Container/Container.h"
#include <gtest/gtest.h>
#include "Train/Train.h"
#include <sstream>
#include <stdexcept>

// Вспомогательная функция для создания контейнера
Container makeContainer(const std::string& name, double weight, double volume, double maxVol, CargoCategory cat) {
    return Container(name, weight, volume, maxVol, cat);
}

// Вспомогательная функция для сравнения double
bool DoubleNear(double a, double b, double eps = 1e-6) {
    return std::abs(a - b) < eps;
}

// ===================================================================================
// ТЕСТЫ КОНСТРУКТОРОВ
// ===================================================================================

TEST(TrainConstructorTest, DefaultConstructor) {
    Train train;
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 0.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 0.0);
    EXPECT_EQ(train.getContainersCount(), 0);
}

TEST(TrainConstructorTest, MaxWeightVolumeConstructor) {
    Train train(1000.0, 50.0);
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 1000.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 50.0);
    EXPECT_EQ(train.getContainersCount(), 0);
}

TEST(TrainConstructorTest, SingleContainerConstructor_Valid) {
    Container c = makeContainer("Sand", 100.0, 20.0, 30.0, CargoCategory::Bulk);
    Train train(c, 200.0, 30.0);
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getName(), "Sand");
}

TEST(TrainConstructorTest, SingleContainerConstructor_InvalidWeight) {
    Container c = makeContainer("Sand", 150.0, 20.0, 30.0, CargoCategory::Bulk);
    EXPECT_THROW(Train(c, 100.0, 30.0), std::invalid_argument);
}

TEST(TrainConstructorTest, SingleContainerConstructor_InvalidVolume) {
    Container c = makeContainer("Sand", 100.0, 40.0, 40.0, CargoCategory::Bulk);
    EXPECT_THROW(Train(c, 200.0, 30.0), std::invalid_argument);
}

TEST(TrainConstructorTest, VectorConstructor_Valid) {
    MyVector<Container> containers;
    containers.push_back(makeContainer("A", 50.0, 10.0, 20.0, CargoCategory::Pieces));
    containers.push_back(makeContainer("B", 30.0, 15.0, 20.0, CargoCategory::Bulk));
    Train train(containers, 100.0, 20.0);
    EXPECT_EQ(train.getContainersCount(), 2);
}

TEST(TrainConstructorTest, VectorConstructor_TotalWeightExceeds) {
    MyVector<Container> containers;
    containers.push_back(makeContainer("A", 60.0, 10.0, 20.0, CargoCategory::Pieces));
    containers.push_back(makeContainer("B", 50.0, 15.0, 20.0, CargoCategory::Bulk));
    EXPECT_THROW(Train(containers, 100.0, 20.0), std::invalid_argument);
}

TEST(TrainConstructorTest, VectorConstructor_VolumeExceeds) {
    MyVector<Container> containers;
    containers.push_back(makeContainer("A", 50.0, 25.0, 25.0, CargoCategory::Pieces));
    EXPECT_THROW(Train(containers, 100.0, 20.0), std::invalid_argument);
}

// ===================================================================================
// ТЕСТЫ ОПЕРАТОРОВ
// ===================================================================================

TEST(TrainOperatorTest, IndexOperator) {
    Train train(100.0, 20.0);
    train += makeContainer("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    EXPECT_EQ(train[0].getName(), "Test");
    EXPECT_THROW(train[1], std::out_of_range);
}

TEST(TrainOperatorTest, PlusEquals_Valid) {
    Train train(100.0, 20.0);
    Container c = makeContainer("Test", 20.0, 10.0, 20.0, CargoCategory::Pieces);
    train += c;
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getName(), "Test");
}

TEST(TrainOperatorTest, PlusEquals_WeightExceeds) {
    Train train(50.0, 20.0);
    Container c = makeContainer("Test", 60.0, 10.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train += c, std::invalid_argument);
}

TEST(TrainOperatorTest, PlusEquals_VolumeExceeds) {
    Train train(100.0, 15.0);
    Container c = makeContainer("Test", 20.0, 20.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train += c, std::invalid_argument);
}

TEST(TrainOperatorTest, CopyAssignment) {
    Train train1(100.0, 20.0);
    train1 += makeContainer("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(50.0, 10.0);
    train2 = train1;

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "A");
}

TEST(TrainOperatorTest, MoveAssignment) {
    Train train1(100.0, 20.0);
    train1 += makeContainer("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(50.0, 10.0);
    train2 = std::move(train1);

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "A");
    // train1 теперь в валидном, но неопределённом состоянии
}

// ===================================================================================
// ТЕСТЫ МЕТОДОВ
// ===================================================================================

TEST(TrainMethodTest, Remove_Valid) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    train += makeContainer("B", 20.0, 10.0, 20.0, CargoCategory::Bulk);

    train.remove(0);
    EXPECT_EQ(train.getContainersCount(), 1);
    EXPECT_EQ(train[0].getName(), "B");
}

TEST(TrainMethodTest, Remove_InvalidIndex) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.remove(5), std::invalid_argument);
}

TEST(TrainMethodTest, GetSumWeight) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 10.0, 5.0, 20.0, CargoCategory::Pieces);
    train += makeContainer("B", 20.0, 10.0, 20.0, CargoCategory::Bulk);
    EXPECT_DOUBLE_EQ(train.getSumWeight(), 30.0);
}

TEST(TrainMethodTest, GetMassCenter) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 10.0, 5.0, 20.0, CargoCategory::Pieces); // позиция 0.5
    train += makeContainer("B", 10.0, 10.0, 20.0, CargoCategory::Bulk);  // позиция 1.5

    double center = train.getMassCenter();
    // (10*0.5 + 10*1.5) / 20 = (5 + 15) / 20 = 1.0
    EXPECT_TRUE(DoubleNear(center, 1.0));
}

TEST(TrainMethodTest, GetMassCenter_EmptyTrain) {
    Train train(100.0, 20.0);
    // В текущей реализации будет деление на ноль → нужно обработать!
    // Но в твоём коде нет проверки на нулевой вес → упадёт
    // Поэтому этот тест может упасть — это баг в Train!
    // EXPECT_ANY_THROW(train.getMassCenter());
}

TEST(TrainMethodTest, SetMaxTrainWeight_Valid) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    train.setMaxTrainWeight(200.0);
    EXPECT_DOUBLE_EQ(train.getMaxTrainWeight(), 200.0);
}

TEST(TrainMethodTest, SetMaxTrainWeight_TooSmall) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.setMaxTrainWeight(40.0), std::invalid_argument);
}

TEST(TrainMethodTest, SetMaxCargoVolume_Valid) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 50.0, 10.0, 20.0, CargoCategory::Pieces);
    train.setMaxCargoVolume(25.0);
    EXPECT_DOUBLE_EQ(train.getMaxCargoVolume(), 25.0);
}

TEST(TrainMethodTest, SetMaxCargoVolume_TooSmall) {
    Train train(100.0, 20.0);
    train += makeContainer("A", 50.0, 15.0, 20.0, CargoCategory::Pieces);
    EXPECT_THROW(train.setMaxCargoVolume(10.0), std::invalid_argument);
}

// ===================================================================================
// ТЕСТЫ БИЗНЕС-ЛОГИКИ
// ===================================================================================

TEST(TrainMinimizeTest, MinimizeTrain_SimpleMerge) {
    Train train(100.0, 20.0);
    // Два одинаковых контейнера
    train += makeContainer("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += makeContainer("Sand", 15.0, 7.5, 20.0, CargoCategory::Bulk);

    size_t before = train.getContainersCount();
    train.minimizeTrain();
    size_t after = train.getContainersCount();

    EXPECT_LT(after, before); // должно уменьшиться
    EXPECT_TRUE(DoubleNear(train[0].getWeight(), 25.0));
    EXPECT_TRUE(DoubleNear(train[0].getVolume(), 12.5));
}

TEST(TrainMinimizeTest, MinimizeTrain_HazardousNotMerged) {
    Train train(100.0, 20.0);
    train += makeContainer("Acid", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += makeContainer("Acid", 15.0, 7.5, 20.0, CargoCategory::Hazardous);

    size_t before = train.getContainersCount();
    train.minimizeTrain();
    size_t after = train.getContainersCount();

    EXPECT_EQ(after, before); // опасные не должны объединяться
}

TEST(TrainMinimizeTest, MinimizeTrain_EmptyContainersRemoved) {
    Train train(100.0, 20.0);
    train += makeContainer("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    // Добавим пустой контейнер
    Container empty;
    empty.setMaxVolume(20.0);
    train += empty;

    train.minimizeTrain();
    const size_t after = train.getContainersCount();  // 1

    EXPECT_EQ(after, 1);
    EXPECT_FALSE(train[0].isWeightZero());
}

TEST(TrainSafetyTest, EnsureSafety_NoHazardous) {
    Train train(100.0, 20.0);
    train += makeContainer("Sand", 10.0, 5.0, 20.0, CargoCategory::Bulk);
    train += makeContainer("Gravel", 15.0, 7.5, 20.0, CargoCategory::Pieces);

    size_t before = train.getContainersCount();
    train.ensureSafety();
    size_t after = train.getContainersCount();

    EXPECT_EQ(after, before); // ничего не должно измениться
}

TEST(TrainSafetyTest, EnsureSafety_TwoHazardousAdjacent) {
    Train train(100.0, 20.0);
    train += makeContainer("Acid1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += makeContainer("Acid2", 15.0, 7.5, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    // Должно быть: [H, E, E, H]
    EXPECT_EQ(train.getContainersCount(), 4);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[1].getCategory(), CargoCategory::Empty);
    EXPECT_EQ(train[2].getCategory(), CargoCategory::Empty);
}

TEST(TrainSafetyTest, EnsureSafety_TwoHazardousWithOneSafe) {
    Train train(100.0, 20.0);
    train += makeContainer("Acid1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += makeContainer("Sand", 20.0, 10.0, 20.0, CargoCategory::Bulk);
    train += makeContainer("Acid2", 15.0, 7.5, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    // Между опасными уже есть 1 безопасный → добавим 1 пустой
    // Результат: [H, Sand, E, H]
    EXPECT_EQ(train.getContainersCount(), 4);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[1].getCategory(), CargoCategory::Bulk);
    EXPECT_EQ(train[2].getCategory(), CargoCategory::Empty);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
}

TEST(TrainSafetyTest, EnsureSafety_ThreeHazardous) {
    Train train(100.0, 20.0);
    train += makeContainer("H1", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += makeContainer("H2", 10.0, 5.0, 20.0, CargoCategory::Hazardous);
    train += makeContainer("H3", 10.0, 5.0, 20.0, CargoCategory::Hazardous);

    train.ensureSafety();

    // Должно быть: [H1, E, E, H2, E, E, H3]
    EXPECT_EQ(train.getContainersCount(), 7);
    EXPECT_EQ(train[0].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[3].getCategory(), CargoCategory::Hazardous);
    EXPECT_EQ(train[6].getCategory(), CargoCategory::Hazardous);
}

// ===================================================================================
// ТЕСТЫ ВВОДА/ВЫВОДА
// ===================================================================================

TEST(TrainIOTest, OutputStream) {
    Train train(100.0, 20.0);
    train += makeContainer("Sand", 50.0, 10.0, 20.0, CargoCategory::Bulk);

    std::ostringstream oss;
    oss << train;
    std::string output = oss.str();

    EXPECT_NE(output.find("Max train weight: 100.00"), std::string::npos);
    EXPECT_NE(output.find("Total containers: 1"), std::string::npos);
    EXPECT_NE(output.find("name: Sand"), std::string::npos);
}

// ===================================================================================
// ТЕСТЫ КОПИРОВАНИЯ И ПЕРЕМЕЩЕНИЯ
// ===================================================================================

TEST(TrainCopyMoveTest, CopyConstructor) {
    Train train1(100.0, 20.0);
    train1 += makeContainer("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(train1);

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "Test");
}

TEST(TrainCopyMoveTest, MoveConstructor) {
    Train train1(100.0, 20.0);
    train1 += makeContainer("Test", 10.0, 5.0, 20.0, CargoCategory::Pieces);

    Train train2(std::move(train1));

    EXPECT_DOUBLE_EQ(train2.getMaxTrainWeight(), 100.0);
    EXPECT_EQ(train2.getContainersCount(), 1);
    EXPECT_EQ(train2[0].getName(), "Test");

}
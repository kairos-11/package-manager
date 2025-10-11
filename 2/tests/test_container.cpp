//
// Created by kairos on 10/12/25.
//

#include <gtest/gtest.h>
#include "Container/Container.h"
#include <sstream>
#include <stdexcept>


// Тесты для конструкторов
TEST(ContainerConstructorTest, DefaultConstructor) {
    const Container c;
    EXPECT_EQ(c.getName(), "unknown");
    EXPECT_TRUE(c.isWeightZero());
    EXPECT_TRUE(c.isVolumeZero());
    EXPECT_TRUE(c.isMaxVolumeZero());
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
}

TEST(ContainerConstructorTest, WeightVolumeConstructor_Valid) {
    const Container c(10.0, 5.0);
    EXPECT_EQ(c.getName(), "unknown");
    EXPECT_DOUBLE_EQ(c.getWeight(), 10.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 5.0);
    EXPECT_DOUBLE_EQ(c.getMaxVolume(), 5.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Hazardous); // по текущей логике
}

TEST(ContainerConstructorTest, WeightVolumeConstructor_Empty) {
    const Container c(0.0, 0.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
}

TEST(ContainerConstructorTest, WeightVolumeConstructor_InvalidWeightNegative) {
    EXPECT_THROW(Container(-1.0, 5.0), std::invalid_argument);
}

TEST(ContainerConstructorTest, WeightVolumeConstructor_InvalidVolumeNegative) {
    EXPECT_THROW(Container(10.0, -1.0), std::invalid_argument);
}

TEST(ContainerConstructorTest, WeightVolumeConstructor_OnlyWeightZero) {
    EXPECT_THROW(Container(0.0, 5.0), std::invalid_argument);
}

TEST(ContainerConstructorTest, WeightVolumeConstructor_OnlyVolumeZero) {
    EXPECT_THROW(Container(10.0, 0.0), std::invalid_argument);
}

TEST(ContainerConstructorTest, FullConstructor_Valid) {
    const Container c("Sand", 100.0, 20.0, 25.0, CargoCategory::Bulk);
    EXPECT_EQ(c.getName(), "Sand");
    EXPECT_DOUBLE_EQ(c.getWeight(), 100.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 20.0);
    EXPECT_DOUBLE_EQ(c.getMaxVolume(), 25.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Bulk);
}

TEST(ContainerConstructorTest, FullConstructor_InvalidMaxVolumeZero) {
    EXPECT_THROW(Container("Sand", 10.0, 5.0, 0.0, CargoCategory::Bulk), std::invalid_argument);
}

TEST(ContainerConstructorTest, FullConstructor_InvalidNameEmpty) {
    EXPECT_THROW(Container("", 10.0, 5.0, 10.0, CargoCategory::Bulk), std::invalid_argument);
}

// Тесты для методов
TEST(ContainerMethodTest, GetDensity) {
    Container c("Water", 1000.0, 1.0, 2.0, CargoCategory::Liquids);
    EXPECT_DOUBLE_EQ(c.getDensity(), 1000.0);

    Container empty;
    EXPECT_DOUBLE_EQ(empty.getDensity(), 0.0);
}

TEST(ContainerMethodTest, SetName) {
    Container c;
    c.setName("NewName");
    EXPECT_EQ(c.getName(), "NewName");

    EXPECT_THROW(c.setName(""), std::invalid_argument);
}

TEST(ContainerMethodTest, SetWeight) {
    Container c("Test", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    c.setWeight(20.0);
    EXPECT_DOUBLE_EQ(c.getWeight(), 20.0);

    // Установка веса в 0 -> категория Empty
    c.setWeight(0.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
    EXPECT_TRUE(c.isWeightZero());

    EXPECT_THROW(c.setWeight(-5.0), std::invalid_argument);
}

TEST(ContainerMethodTest, SetVolume) {
    Container c("Test", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    c.setVolume(7.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 7.0);

    // Установка объёма в 0 -> категория Empty
    c.setVolume(0.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
    EXPECT_TRUE(c.isVolumeZero());

    EXPECT_THROW(c.setVolume(-1.0), std::invalid_argument);
    EXPECT_THROW(c.setVolume(15.0), std::invalid_argument); // больше maxVolume
}

TEST(ContainerMethodTest, SetMaxVolume) {
    Container c;
    c.setMaxVolume(50.0);
    EXPECT_DOUBLE_EQ(c.getMaxVolume(), 50.0);
    EXPECT_THROW(c.setMaxVolume(-10.0), std::invalid_argument);
}

TEST(ContainerMethodTest, SetCategory) {
    Container c;
    c.setCategory(CargoCategory::Gases);
    EXPECT_EQ(c.getCategory(), CargoCategory::Gases);
}

// Тесты для reloadWeight
TEST(ContainerMethodTest, ReloadWeight_Valid) {
    Container from("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    Container to("Sand", 0.0, 0.0, 10.0, CargoCategory::Empty);

    double remaining = from.reloadWeight(to, 4.0);
    EXPECT_DOUBLE_EQ(remaining, 6.0);
    EXPECT_DOUBLE_EQ(from.getWeight(), 6.0);
    EXPECT_DOUBLE_EQ(to.getWeight(), 4.0);
}

TEST(ContainerMethodTest, ReloadWeight_HazardousNotAllowed) {
    Container from("Acid", 10.0, 5.0, 10.0, CargoCategory::Hazardous);
    Container to("Acid", 0.0, 0.0, 10.0, CargoCategory::Empty);
    EXPECT_THROW(from.reloadWeight(to, 2.0), std::invalid_argument);
}

TEST(ContainerMethodTest, ReloadWeight_InvalidName) {
    Container from("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    Container to("Gravel", 0.0, 0.0, 10.0, CargoCategory::Bulk);
    EXPECT_THROW(from.reloadWeight(to, 2.0), std::invalid_argument);
}

// Тесты для addWeight
TEST(ContainerMethodTest, AddWeight_Valid) {
    Container c("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    double newWeight = c.addWeight(4.0);
    EXPECT_DOUBLE_EQ(newWeight, 14.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 7.0);
}

TEST(ContainerMethodTest, AddWeight_ToEmpty) {
    Container c; // Empty
    // В текущей реализации: плотность = 1
    const double newWeight = c.addWeight(5.0);
    EXPECT_DOUBLE_EQ(newWeight, 5.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 5.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Hazardous); // по логике addWeight
}

TEST(ContainerMethodTest, AddWeight_FullContainer) {
    Container c("Sand", 10.0, 10.0, 10.0, CargoCategory::Bulk);
    EXPECT_THROW(c.addWeight(1.0), std::invalid_argument);
}

// Тесты для operator>>
TEST(ContainerOperatorTest, ReloadOperator_Valid) {
    Container from("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    Container to("Sand", 0.0, 0.0, 10.0, CargoCategory::Empty);

    Container& result = (from >> to);
    EXPECT_EQ(&result, &to);
    EXPECT_DOUBLE_EQ(from.getWeight(), 0.0);
    EXPECT_DOUBLE_EQ(to.getWeight(), 10.0);
    EXPECT_EQ(to.getCategory(), CargoCategory::Bulk);
    EXPECT_EQ(to.getName(), "Sand");
}

TEST(ContainerOperatorTest, ReloadOperator_HazardousNotAllowed) {
    Container from("Acid", 10.0, 5.0, 10.0, CargoCategory::Hazardous);
    Container to("Acid", 0.0, 0.0, 10.0, CargoCategory::Empty);
    EXPECT_THROW(from >> to, std::invalid_argument);
}

// Тесты для операторов ввода/вывода
TEST(ContainerIOTest, OutputStream) {
    Container c("Sand", 100.0, 20.0, 25.0, CargoCategory::Bulk);
    std::ostringstream oss;
    oss << c;
    std::string output = oss.str();
    EXPECT_NE(output.find("name: Sand"), std::string::npos);
    EXPECT_NE(output.find("cargo category: 2"), std::string::npos); // Bulk = 2
}

TEST(ContainerIOTest, InputStream_Valid) {
    std::istringstream iss("Water 1000.0 1.0 2.0 3"); // Liquids = 3
    Container c;
    iss >> c;
    EXPECT_EQ(c.getName(), "Water");
    EXPECT_DOUBLE_EQ(c.getWeight(), 1000.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 1.0);
    EXPECT_DOUBLE_EQ(c.getMaxVolume(), 2.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Liquids);
}

TEST(ContainerIOTest, InputStream_Invalid) {
    std::istringstream iss("Bad -10 5 10 1");
    Container c;
    iss >> c;
    EXPECT_TRUE(iss.fail());
}

// Тесты для граничных случаев
TEST(ContainerEdgeCaseTest, ZeroValues) {
    Container c(0.0, 0.0);
    EXPECT_TRUE(c.isWeightZero());
    EXPECT_TRUE(c.isVolumeZero());
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
}

TEST(ContainerEdgeCaseTest, DensityZeroVolume) {
    Container c;
    EXPECT_DOUBLE_EQ(c.getDensity(), 0.0);
}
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
    EXPECT_EQ(c.getCategory(), CargoCategory::Hazardous);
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

TEST(ContainerConstructorTest, FullConstructor_NegativeWeight) {
    EXPECT_THROW(Container("a", -10.0, 5.0, 10.0, CargoCategory::Bulk), std::invalid_argument);
}

TEST(ContainerConstructorTest, FullConstructor_NegativeVolume) {
    EXPECT_THROW(Container("a", 10.0, -5.0, 10.0, CargoCategory::Bulk), std::invalid_argument);
}

TEST(ContainerConstructorTest, FullConstructor_WeightXorVolumeZeros) {
    EXPECT_THROW(Container("a", 0.0, 5.0, 10.0, CargoCategory::Bulk), std::invalid_argument);
}

// Тесты для методов
TEST(ContainerMethodTest, GetDensity) {
    const Container c("Water", 1000.0, 1.0, 2.0, CargoCategory::Liquids);
    EXPECT_DOUBLE_EQ(c.getDensity(), 1000.0);

    const Container empty;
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

    c.setWeight(0.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
    EXPECT_TRUE(c.isWeightZero());

    EXPECT_THROW(c.setWeight(-5.0), std::invalid_argument);
}

TEST(ContainerMethodTest, SetVolume) {
    Container c("Test", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    c.setVolume(7.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 7.0);

    c.setVolume(0.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
    EXPECT_TRUE(c.isVolumeZero());

    EXPECT_THROW(c.setVolume(-1.0), std::invalid_argument);
    EXPECT_THROW(c.setVolume(15.0), std::invalid_argument);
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

    const double remaining = from.reloadWeight(to, 4.0);
    EXPECT_DOUBLE_EQ(remaining, 6.0);
    EXPECT_DOUBLE_EQ(from.getWeight(), 6.0);
    EXPECT_DOUBLE_EQ(to.getWeight(), 4.0);
}

TEST(ContainerMethodTest, ReloadWeight_NegativeArgument) {
    Container from("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    Container to("Sand", 0.0, 0.0, 10.0, CargoCategory::Empty);

    EXPECT_THROW(from.reloadWeight(to, -4.0), std::invalid_argument);
}

TEST(ContainerMethodTest, ReloadWeight_HazardousNotAllowed) {
    Container from("Acid", 10.0, 5.0, 10.0, CargoCategory::Hazardous);
    Container to("Acid", 0.0, 0.0, 10.0, CargoCategory::Empty);
    EXPECT_THROW(from.reloadWeight(to, 2.0), std::invalid_argument);
}

TEST(ContainerMethodTest, ReloadWeight_AlreadyFull) {
    Container from("A", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    Container to("A", 10.0, 10.0, 10.0, CargoCategory::Pieces);
    EXPECT_THROW(from.reloadWeight(to, 2.0), std::invalid_argument);
}

TEST(ContainerMethodTest, ReloadWeight_NegativeResult) {
    Container from("A", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    Container to("A", 1.0, 1.0, 10.0, CargoCategory::Pieces);
    EXPECT_THROW(from.reloadWeight(to, 20.0), std::invalid_argument);
}

TEST(ContainerMethodTest, ReloadWeight_InvalidName) {
    Container from("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    Container to("Gravel", 0.0, 0.0, 10.0, CargoCategory::Bulk);
    EXPECT_THROW(from.reloadWeight(to, 2.0), std::invalid_argument);
}

TEST(ContainerMethodTest, ReloadWeight_InvalidNameButEmpty) {
    Container from("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    Container to("AMOGUS", 0.0, 0.0, 10.0, CargoCategory::Empty);
    EXPECT_EQ(from.reloadWeight(to, 2.0), 8.0);
}

TEST(ContainerMethodTest, AddWeight_Valid) {
    Container c("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    const double newWeight = c.addWeight(4.0);
    EXPECT_DOUBLE_EQ(newWeight, 14.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 7.0);
}

TEST(ContainerMethodTest, AddWeight_NegativeArgument) {
    Container c("Sand", 10.0, 5.0, 10.0, CargoCategory::Bulk);
    EXPECT_THROW(c.addWeight(-4.0), std::invalid_argument);
}

TEST(ContainerMethodTest, AddWeight_ToEmpty) {
    Container c;
    const double newWeight = c.addWeight(5.0);
    EXPECT_DOUBLE_EQ(newWeight, 5.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 5.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Hazardous);
}

TEST(ContainerMethodTest, AddWeight_FullContainer) {
    Container c("Sand", 10.0, 10.0, 10.0, CargoCategory::Bulk);
    EXPECT_THROW(c.addWeight(1.0), std::invalid_argument);
}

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

TEST(ContainerOperatorTest, ReloadOperator_DifferentNames) {
    Container from("A", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    Container to("B", 0.0, 0.0, 10.0, CargoCategory::Pieces);
    EXPECT_THROW(from >> to, std::invalid_argument);
}

TEST(ContainerOperatorTest, ReloadOperator_DifferentCategories) {
    Container from("A", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    Container to("A", 0.0, 0.0, 10.0, CargoCategory::Bulk);
    EXPECT_THROW(from >> to, std::invalid_argument);
}

TEST(ContainerOperatorTest, ReloadOperator_AlreadyFull) {
    Container from("A", 10.0, 5.0, 10.0, CargoCategory::Pieces);
    Container to("A", 10.0, 10.0, 10.0, CargoCategory::Pieces);
    EXPECT_THROW(from >> to, std::invalid_argument);
}

TEST(ContainerOperatorTest, ReloadOperator_EmptySource) {
    Container from("A", 0.0, 0.0, 10.0, CargoCategory::Pieces);
    Container to("A", 0.0, 0.0, 10.0, CargoCategory::Pieces);
    EXPECT_THROW(from >> to, std::invalid_argument);
}


TEST(ContainerIOTest, OutputStream) {
    const Container c("Sand", 100.0, 20.0, 25.0, CargoCategory::Bulk);
    std::ostringstream oss;
    oss << c;
    std::string output = oss.str();
    EXPECT_NE(output.find("name: Sand"), std::string::npos);
    EXPECT_NE(output.find("cargo category: 2"), std::string::npos);
}

TEST(ContainerIOTest, InputStream_Valid) {
    std::istringstream iss("Water 1000.0 1.0 2.0 3");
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

TEST(ContainerIOTest, InputStream_CatchExceptionSetsFailbit) {
    std::istringstream iss("Oil 10 5 20 999");
    Container c;

    iss >> c;
    EXPECT_EQ(c.getName(), "Oil");
    EXPECT_DOUBLE_EQ(c.getWeight(), 10.0);
    EXPECT_DOUBLE_EQ(c.getVolume(), 5.0);
    EXPECT_DOUBLE_EQ(c.getMaxVolume(), 20.0);
    EXPECT_EQ(c.getCategory(), CargoCategory::Hazardous);
}


TEST(ContainerEdgeCaseTest, ZeroValues) {
    const Container c(0.0, 0.0);
    EXPECT_TRUE(c.isWeightZero());
    EXPECT_TRUE(c.isVolumeZero());
    EXPECT_EQ(c.getCategory(), CargoCategory::Empty);
}

TEST(ContainerEdgeCaseTest, DensityZeroVolume) {
    const Container c;
    EXPECT_DOUBLE_EQ(c.getDensity(), 0.0);
}
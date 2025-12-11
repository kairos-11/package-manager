// Package_test.cpp
#include <gtest/gtest.h>
#include <sstream>
#include <fstream>
#include <limits>
#include <memory>
#include "../src/model/entities/Package.h"

void ClearInputStream(std::istream& is) {
    is.clear();
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

class PackageTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(PackageTest, DefaultConstructor) {
    Package p;
    EXPECT_EQ(PackageType::MAIN, p.getType());
    EXPECT_EQ("", p.getName());
    EXPECT_EQ("", p.getPublisher());
    EXPECT_EQ(0u, p.getVersion());
    EXPECT_EQ(0u, p.getLastVersion());
    EXPECT_FALSE(p.isInstalled());
    EXPECT_TRUE(p.getRequiredPackageNames().empty());
    EXPECT_TRUE(p.getRequiredPackageObjects().empty());
}

TEST_F(PackageTest, FullConstructor) {
    std::vector<std::string> names = {"dep1", "dep2"};
    std::vector<std::shared_ptr<IPackageBase>> objs = {
        std::make_shared<Package>("dep1", "pub", 1, 1),
        nullptr
    };

    Package p(PackageType::AUXILIARY, "TestPkg", "TestPub", 10, 5, names, objs, true);

    EXPECT_EQ(PackageType::AUXILIARY, p.getType());
    EXPECT_EQ("TestPkg", p.getName());
    EXPECT_EQ("TestPub", p.getPublisher());
    EXPECT_EQ(5u, p.getVersion());
    EXPECT_EQ(10u, p.getLastVersion());
    EXPECT_TRUE(p.isInstalled());
    ASSERT_EQ(2u, p.getRequiredPackageNames().size());
    EXPECT_EQ("dep1", p.getRequiredPackageNames()[0]);
    EXPECT_EQ("dep2", p.getRequiredPackageNames()[1]);
    ASSERT_EQ(2u, p.getRequiredPackageObjects().size());
    EXPECT_NE(nullptr, p.getRequiredPackageObjects()[0]);
    EXPECT_EQ(nullptr, p.getRequiredPackageObjects()[1]);
}

TEST_F(PackageTest, SimpleConstructor) {
    Package p("MyPkg", "MyPub", 20, 15);
    EXPECT_EQ(PackageType::MAIN, p.getType());
    EXPECT_EQ("MyPkg", p.getName());
    EXPECT_EQ("MyPub", p.getPublisher());
    EXPECT_EQ(15u, p.getCurrentVersion());
    EXPECT_EQ(20u, p.getLastVersion());
    EXPECT_FALSE(p.isInstalled());
}

TEST_F(PackageTest, GettersSetters) {
    Package p;
    p.setName("NewName");
    p.setPublisher("NewPub");
    p.setCurrentVersion(30);
    p.setLastVersion(40);
    p.setType(PackageType::AUXILIARY);
    p.setInstalled(true);

    EXPECT_EQ("NewName", p.getName());
    EXPECT_EQ("NewPub", p.getPublisher());
    EXPECT_EQ(30u, p.getVersion());
    EXPECT_EQ(40u, p.getLastVersion());
    EXPECT_EQ(PackageType::AUXILIARY, p.getType());
    EXPECT_TRUE(p.isInstalled());
}

TEST_F(PackageTest, UpdateAvailability) {
    Package p("Pkg", "Pub", 10, 5);
    EXPECT_TRUE(p.isUpdateAvailable());
    EXPECT_EQ(5u, p.getUpdateDifference());

    p.setCurrentVersion(10);
    EXPECT_FALSE(p.isUpdateAvailable());
    EXPECT_EQ(0u, p.getUpdateDifference());

    p.setCurrentVersion(15);
    EXPECT_FALSE(p.isUpdateAvailable());
    EXPECT_EQ(0u, p.getUpdateDifference());
}

TEST_F(PackageTest, AddRemoveDependencies) {
    Package p;
    auto dep1 = std::make_shared<Package>("dep1", "pub", 1, 1);
    auto dep2 = std::make_shared<Package>("dep2", "pub", 1, 1);

    p.addRequiredPackage("dep1", dep1);
    p.addRequiredPackage("dep2");

    ASSERT_EQ(2u, p.getRequiredPackageNames().size());
    EXPECT_EQ("dep1", p.getRequiredPackageNames()[0]);
    EXPECT_EQ("dep2", p.getRequiredPackageNames()[1]);
    EXPECT_EQ(dep1, p.getRequiredPackageObjects()[0]);
    EXPECT_EQ(nullptr, p.getRequiredPackageObjects()[1]);

    EXPECT_TRUE(p.removeRequiredPackage("dep1"));
    ASSERT_EQ(1u, p.getRequiredPackageNames().size());
    EXPECT_EQ("dep2", p.getRequiredPackageNames()[0]);
    ASSERT_EQ(1u, p.getRequiredPackageObjects().size());

    EXPECT_FALSE(p.removeRequiredPackage("nonexistent"));
}

TEST_F(PackageTest, ResolveRequirements) {
    Package p;
    p.addRequiredPackage("dep1");
    p.addRequiredPackage("dep2");

    auto obj1 = std::make_shared<Package>("dep1", "pub", 1, 1);
    auto obj2 = std::make_shared<Package>("dep2", "pub", 1, 1);

    EXPECT_TRUE(p.resolveRequiredPackage("dep1", obj1));
    EXPECT_TRUE(p.resolveRequiredPackage("dep2", obj2));

    EXPECT_EQ(obj1, p.getRequiredPackageObjects()[0]);
    EXPECT_EQ(obj2, p.getRequiredPackageObjects()[1]);

    EXPECT_FALSE(p.resolveRequiredPackage("unknown", nullptr));
}

TEST_F(PackageTest, AllRequirementsResolved) {
    Package p;
    p.addRequiredPackage("dep1");
    p.addRequiredPackage("dep2", std::make_shared<Package>());

    EXPECT_FALSE(p.areAllRequirementsResolved());

    p.resolveRequiredPackage("dep1", std::make_shared<Package>());
    EXPECT_TRUE(p.areAllRequirementsResolved());
}

TEST_F(PackageTest, InputFromStream) {
    Package p;

    std::istringstream input(
        "1\n"                  // type: AUXILIARY
        "MyPackage\n"          // name
        "MyPublisher\n"        // publisher
        "5\n"                  // current version
        "10\n"                 // last version
        "1\n"                  // installed: yes
        "2\n"                  // number of deps
        "dep1\n"
        "dep2\n"
    );
    std::ostringstream output;

    p.input(input, output);

    EXPECT_EQ(PackageType::AUXILIARY, p.getType());
    EXPECT_EQ("MyPackage", p.getName());
    EXPECT_EQ("MyPublisher", p.getPublisher());
    EXPECT_EQ(5u, p.getVersion());
    EXPECT_EQ(10u, p.getLastVersion());
    EXPECT_TRUE(p.isInstalled());
    ASSERT_EQ(2u, p.getRequiredPackageNames().size());
    EXPECT_EQ("dep1", p.getRequiredPackageNames()[0]);
    EXPECT_EQ("dep2", p.getRequiredPackageNames()[1]);
}

TEST_F(PackageTest, OutputToStream) {
    Package p(PackageType::AUXILIARY, "TestPkg", "TestPub", 15, 8, {"dep1", "dep2"}, {}, true);
    auto obj = std::make_shared<Package>();
    p.resolveRequiredPackage("dep1", obj);

    std::ostringstream os;
    p.output(os);

    std::string out = os.str();
    EXPECT_NE(out.find("Package Type: AUXILIARY"), std::string::npos);
    EXPECT_NE(out.find("Name: TestPkg"), std::string::npos);
    EXPECT_NE(out.find("Publisher: TestPub"), std::string::npos);
    EXPECT_NE(out.find("Current Version: 8"), std::string::npos);
    EXPECT_NE(out.find("Last Version: 15"), std::string::npos);
    EXPECT_NE(out.find("Installed: Yes"), std::string::npos);
    EXPECT_NE(out.find("Required Packages (2):"), std::string::npos);
    EXPECT_NE(out.find("1. dep1 [Object available]"), std::string::npos);
    EXPECT_NE(out.find("2. dep2"), std::string::npos);
}

TEST_F(PackageTest, ExportFile) {
    Package p(PackageType::AUXILIARY, "MyPkg", "MyPub", 20, 10, {"depA", "depB"}, {}, false);

    std::ostringstream os;
    p.export_file(os);

    std::string expected =
        "1\n"
        "MyPkg\n"
        "MyPub\n"
        "10\n"
        "20\n"
        "0\n"
        "2\n"
        "depA\n"
        "depB\n";

    EXPECT_EQ(expected, os.str());
}

TEST_F(PackageTest, LoadFile) {
    std::istringstream input(
        "NAME\n"
        "PUBLISHER\n"
        "1\n"          // current version
        "10\n"         // last version
        "0\n"          // not installed
        "2\n"          // 2 dependencies
        "dependency1\n"
        "dependency2\n"
    );

    Package p;
    p.load_file(input);

    EXPECT_EQ(PackageType::MAIN, p.getType());
    EXPECT_EQ("NAME", p.getName());
    EXPECT_EQ("PUBLISHER", p.getPublisher());
    EXPECT_EQ(1u, p.getVersion());
    EXPECT_EQ(10u, p.getLastVersion());
    EXPECT_FALSE(p.isInstalled());
    ASSERT_EQ(2u, p.getRequiredPackageNames().size());
    EXPECT_EQ("dependency1", p.getRequiredPackageNames()[0]);
    EXPECT_EQ("dependency2", p.getRequiredPackageNames()[1]);
    EXPECT_TRUE(p.getRequiredPackageObjects().empty());
}

TEST_F(PackageTest, LoadFileSkipsEmptyLines) {
    std::istringstream input(
        "\n"           // skipped
        "\n"
        "RealName\n"
        "\n"           // empty line between name and publisher
        "RealPub\n"
        "5\n"
        "8\n"
        "1\n"
        "0\n"          // no deps
    );

    Package p;
    p.load_file(input);

    EXPECT_EQ(PackageType::MAIN, p.getType());
    EXPECT_EQ("RealName", p.getName());
    EXPECT_EQ("RealPub", p.getPublisher());
    EXPECT_EQ(5u, p.getVersion());
    EXPECT_EQ(8u, p.getLastVersion());
    EXPECT_TRUE(p.isInstalled());
    EXPECT_TRUE(p.getRequiredPackageNames().empty());
}

TEST_F(PackageTest, LoadFileThrowsOnUnexpectedEOF) {
    std::istringstream input("1\nNAME\n");

    Package p;
    EXPECT_THROW(p.load_file(input), std::runtime_error);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
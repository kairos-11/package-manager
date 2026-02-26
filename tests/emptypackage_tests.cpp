#include <gtest/gtest.h>
#include <sstream>

#include "../src/model/entities/EmptyPackage.h"
#include "../src/model/entities/Package.h"

TEST(EmptyPackageTest, ConstructWithLinkedPackage) {
    auto pkg = std::make_shared<Package>("Real", "Pub", 2, 1);

    EmptyPackage ep(pkg);

    EXPECT_EQ(ep.getType(), PackageType::EMPTY);
    EXPECT_EQ(ep.getLinkedPackageName(), "Real");
    EXPECT_EQ(ep.getName(), "Real (EMPTY)");
    EXPECT_EQ(ep.getVersion(), 1);
    EXPECT_FALSE(ep.isInstalled());
}

TEST(EmptyPackageTest, ConstructWithLinkedNameOnly) {
    EmptyPackage ep("GhostPackage");

    EXPECT_EQ(ep.getLinkedPackageName(), "GhostPackage");
    EXPECT_EQ(ep.getName(), "GhostPackage (EMPTY)");
    EXPECT_EQ(ep.getVersion(), 0);
    EXPECT_FALSE(ep.isInstalled());
}

TEST(EmptyPackageTest, SetLinkedPackageSetsVersion) {
    EmptyPackage ep("Unknown");
    auto real = std::make_shared<Package>("B", "Pub", 10, 5);

    ep.setLinkedPackage(real);

    EXPECT_EQ(ep.getLinkedPackage()->getVersion(), 5);
    EXPECT_EQ(ep.getVersion(), 5);
}

TEST(EmptyPackageTest, SetInstalledForwardsToLinkedPackage) {
    auto pkg = std::make_shared<Package>("Real", "Pub", 3, 2);
    EmptyPackage ep(pkg);

    ep.setInstalled(true);
    EXPECT_TRUE(pkg->isInstalled());
}

TEST(EmptyPackageTest, InputReadsNewLinkedName) {
    EmptyPackage ep("OldName");

    std::istringstream iss("\nNewName");
    std::ostringstream oss;

    ep.input(iss, oss);

    EXPECT_EQ(ep.getLinkedPackageName(), "NewName");
    EXPECT_EQ(ep.getName(), "NewName (EMPTY)");
}

TEST(EmptyPackageTest, OutputPrintsAllFields) {
    EmptyPackage ep("X");
    std::ostringstream oss;

    ep.output(oss);

    std::string out = oss.str();
    EXPECT_NE(out.find("Package Type: EMPTY"), std::string::npos);
    EXPECT_NE(out.find("Name: X (EMPTY)"), std::string::npos);
    EXPECT_NE(out.find("Linked Package: X"), std::string::npos);
}

TEST(EmptyPackageTest, LoadFileReadsName) {
    std::istringstream iss("NewLinked\n");
    EmptyPackage ep("Old");

    ep.load_file(iss);

    EXPECT_EQ(ep.getLinkedPackageName(), "NewLinked");
    EXPECT_EQ(ep.getName(), "NewLinked (EMPTY)");
}

TEST(EmptyPackageTest, LoadFileThrowsOnEOF) {
    std::istringstream iss("");
    EmptyPackage ep("Old");

    EXPECT_THROW(ep.load_file(iss), std::runtime_error);
}

TEST(EmptyPackageTest, ExportFileWritesData) {
    EmptyPackage ep("TestName");
    std::ostringstream oss;

    ep.export_file(oss);

    std::string out = oss.str();
    EXPECT_NE(out.find("2"), std::string::npos);
    EXPECT_NE(out.find("TestName"), std::string::npos);
}

#include <gtest/gtest.h>

// tests/package_tests.cpp
#include <gtest/gtest.h>
#include <sstream>
#include <memory>
#include <vector>
#include <string>

#include "../src/model/entities/Package.h"
#include "../src/model/entities/EmptyPackage.h"
#include "../src/model/entities/interface/IPackageBase.h"

using namespace std;

TEST(PackageConstructorsAndAccessors, DefaultAndParamCtor) {
    Package def;
    EXPECT_EQ(def.getType(), PackageType::MAIN);
    EXPECT_EQ(def.getVersion(), 0u);
    EXPECT_FALSE(def.isInstalled());

    vector<string> deps = {"a", "b"};
    vector<shared_ptr<IPackageBase>> objs;
    objs.push_back(nullptr);
    Package p(PackageType::AUXILIARY, "pkg", "pub", 10, 5, deps, objs, true);

    EXPECT_EQ(p.getType(), PackageType::AUXILIARY);
    EXPECT_EQ(p.getName(), "pkg");
    EXPECT_EQ(p.getPublisher(), "pub");
    EXPECT_EQ(p.getLastVersion(), 10u);
    EXPECT_EQ(p.getCurrentVersion(), 5u);
    EXPECT_TRUE(p.isInstalled());
    EXPECT_EQ(p.getRequiredPackageNames().size(), deps.size());
    EXPECT_EQ(p.getRequiredPackageObjects().size(), objs.size());
}

TEST(PackageUpdateChecks, UpdateAvailableAndDifference) {
    Package p("n", "pub", 10, 5);
    EXPECT_TRUE(p.isUpdateAvailable());
    EXPECT_EQ(p.getUpdateDifference(), 5u);

    p.setCurrentVersion(10);
    EXPECT_FALSE(p.isUpdateAvailable());
    EXPECT_EQ(p.getUpdateDifference(), 0u);
}

TEST(PackageExportLoadRoundTrip, ExportThenLoad) {
    // create package, export to string, then create a fresh package and load from the stream
    Package p(PackageType::MAIN, "name1", "mypub", 7, 3, {"dep1", "dep2"}, {}, true);
    std::ostringstream os;
    p.export_file(os);
    std::string exported = os.str();

    // exported format begins with type integer + newline then lines of fields - matches export_file code
    // Now simulate reading (the class load_file expects lines without empty lines)
    std::istringstream is(exported);

    // Create an empty Package object and call load_file
    Package loaded;
    loaded.load_file(is);

    EXPECT_EQ(loaded.getName(), "name1");
    EXPECT_EQ(loaded.getPublisher(), "mypub");
    EXPECT_EQ(loaded.getCurrentVersion(), 3u);
    EXPECT_EQ(loaded.getLastVersion(), 7u);
    EXPECT_TRUE(loaded.isInstalled());
    EXPECT_EQ(loaded.getRequiredPackageNames().size(), 2u);
    EXPECT_EQ(loaded.getRequiredPackageNames()[0], "dep1");
    EXPECT_EQ(loaded.getRequiredPackageNames()[1], "dep2");
}

TEST(PackageLoadFileThrowsOnTruncatedInput, MissingLines) {
    // Build a truncated file: only name line (simulate missing other required lines)
    std::string truncated =
        std::to_string(static_cast<int>(PackageType::MAIN)) + "\n" +
        "onlyname\n"; // missing publisher, versions, flags, etc.

    std::istringstream is(truncated);
    Package p;
    // load_file expects lines without empty lines and will throw if EOF encountered prematurely
    EXPECT_THROW(p.load_file(is), std::runtime_error);
}

TEST(PackageInputOutput, InputReadsAndOutputContainsValues) {
    // Compose an input stream that mimics the console interaction expected by input()
    // Format (lines):
    // typeInt\n
    // name\n
    // publisher\n
    // currentVersion\n
    // lastVersion\n
    // installedInt\n
    // numRequirements\n
    // dep1\n
    // dep2\n
    std::ostringstream in_builder;
    in_builder << 0 << "\n";                  // type 0 = MAIN
    in_builder << "InteractiveName\n";
    in_builder << "ThePublisher\n";
    in_builder << 4 << "\n";                  // currentVersion
    in_builder << 6 << "\n";                  // lastVersion
    in_builder << 1 << "\n";                  // installed
    in_builder << 2 << "\n";                  // number of required packages
    in_builder << "depX\n";
    in_builder << "depY\n";

    std::istringstream is(in_builder.str());
    std::ostringstream os;

    Package p;
    p.input(is, os);

    // Verify fields read correctly
    EXPECT_EQ(p.getName(), "InteractiveName");
    EXPECT_EQ(p.getPublisher(), "ThePublisher");
    EXPECT_EQ(p.getCurrentVersion(), 4u);
    EXPECT_EQ(p.getLastVersion(), 6u);
    EXPECT_TRUE(p.isInstalled());
    EXPECT_EQ(p.getRequiredPackageNames().size(), 2u);
    EXPECT_EQ(p.getRequiredPackageNames()[0], "depX");
    EXPECT_EQ(p.getRequiredPackageNames()[1], "depY");

    // Check output() contains some expected textual fragments
    std::ostringstream out;
    p.output(out);
    std::string outStr = out.str();
    EXPECT_NE(outStr.find("Name: InteractiveName"), std::string::npos);
    EXPECT_NE(outStr.find("Publisher: ThePublisher"), std::string::npos);
    EXPECT_NE(outStr.find("Required Packages (2):"), std::string::npos);
}

TEST(PackageRequirementsManipulation, AddRemoveResolveAndAreAllResolved) {
    Package mainPkg(PackageType::MAIN, "main", "pub", 2, 1, {"auxA", "auxB"}, {}, false);

    // Initially required names present, objects empty
    EXPECT_EQ(mainPkg.getRequiredPackageNames().size(), 2u);
    EXPECT_EQ(mainPkg.getRequiredPackageObjects().size(), 0u);
    EXPECT_FALSE(mainPkg.areAllRequirementsResolved());

    // addRequiredPackage appends to both lists
    mainPkg.addRequiredPackage("auxC", nullptr);
    EXPECT_EQ(mainPkg.getRequiredPackageNames().back(), "auxC");
    EXPECT_EQ(mainPkg.getRequiredPackageObjects().size(), 1u);
    EXPECT_FALSE(mainPkg.areAllRequirementsResolved());

    // resolveRequiredPackage: when index exists in requiredPackageNames and requiredPackageObjects has element, set it
    // Prepare fake IPackageBase to resolve
    struct Dummy : IPackageBase {
        PackageType t{PackageType::AUXILIARY}; std::string n;
        Dummy(std::string s):n(std::move(s)){}
        PackageType getType() const override { return t; }
        std::string getName() const override { return n; }
        size_t getVersion() const override { return 1; }
        bool isInstalled() const override { return false; }
        void setInstalled(bool) override {}
        void input(std::istream&, std::ostream&) override {}
        void output(std::ostream&) override {}
        void load_file(std::istream&) override {}
        void export_file(std::ostream&) override {}
    };

    auto dummyA = std::make_shared<Dummy>("auxA");
    auto dummyB = std::make_shared<Dummy>("auxB");

    // Resolve "auxA" (index 0) but requiredPackageObjects currently shorter => resolveRequiredPackage must push
    EXPECT_TRUE(mainPkg.resolveRequiredPackage("auxA", dummyA));
    // After that, objects vector must contain dummyA at index 0
    const auto& objs = mainPkg.getRequiredPackageObjects();
    ASSERT_GT(objs.size(), 0u);
    EXPECT_EQ(objs[0]->getName(), "auxA");

    // Resolve "auxB" similarly
    EXPECT_TRUE(mainPkg.resolveRequiredPackage("auxB", dummyB));
    EXPECT_EQ(mainPkg.getRequiredPackageObjects().size(), 2u);
    EXPECT_EQ(mainPkg.getRequiredPackageObjects()[1]->getName(), "auxB");

    // Now areAllRequirementsResolved should still be false because auxC requires object index 2 which is nullptr
    EXPECT_FALSE(mainPkg.areAllRequirementsResolved());

    // Provide resolution for auxC
    auto dummyC = std::make_shared<Dummy>("auxC");
    EXPECT_TRUE(mainPkg.resolveRequiredPackage("auxC", dummyC));
    EXPECT_TRUE(mainPkg.areAllRequirementsResolved());

    // Test removeRequiredPackage removes both name and object (where present)
    EXPECT_TRUE(mainPkg.removeRequiredPackage("auxB")); // should remove auxB and its object
    // auxB gone
    auto namesAfter = mainPkg.getRequiredPackageNames();
    EXPECT_EQ(find(namesAfter.begin(), namesAfter.end(), "auxB"), namesAfter.end());
    // object list sizes should have adjusted accordingly (either decreased or kept consistent)
}

TEST(PackageResolveBehaviourReplaceExisting, ReplaceObjectWhenIndexExists) {
    // create package with required names and objects vector length already matching
    vector<string> names = {"x", "y"};
    vector<shared_ptr<IPackageBase>> objs = { nullptr, nullptr };
    Package p(PackageType::MAIN, "t", "p", 5, 1, names, objs, false);

    struct D : IPackageBase {
        std::string n; D(std::string s):n(std::move(s)){}
        PackageType getType() const override { return PackageType::AUXILIARY; }
        std::string getName() const override { return n; }
        size_t getVersion() const override { return 1; }
        bool isInstalled() const override { return false; }
        void setInstalled(bool) override {}
        void input(std::istream&, std::ostream&) override {}
        void output(std::ostream&) override {}
        void load_file(std::istream&) override {}
        void export_file(std::ostream&) override {}
    };

    auto a = make_shared<D>("x");
    EXPECT_TRUE(p.resolveRequiredPackage("x", a));
    EXPECT_EQ(p.getRequiredPackageObjects().size(), 2u);
    EXPECT_EQ(p.getRequiredPackageObjects()[0]->getName(), "x");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

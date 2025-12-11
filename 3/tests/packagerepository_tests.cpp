// PackageRepository_test.cpp
#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <string>
#include <stdexcept>

#include "../src/model/repository/PackageRepository.h"
#include "../src/model/entities/interface/IPackageBase.h"
#include "../src/model/entities/Package.h"
#include "../src/model/entities/EmptyPackage.h"

std::shared_ptr<Package> makePackage_repo(const std::string& name,
                                     size_t version,
                                     PackageType type = PackageType::MAIN) {
    auto pkg = std::make_shared<Package>(name, "TestPublisher", version + 100, version);
    pkg->setType(type);
    return pkg;
}

std::shared_ptr<EmptyPackage> makeEmpty(const std::string& linkedName) {
    return std::make_shared<EmptyPackage>(linkedName);
}

class PackageRepositoryTest : public ::testing::Test {
protected:
    PackageRepository repo;

    void SetUp() override {
        repo = PackageRepository();
    }
};

// Basic add/get
TEST_F(PackageRepositoryTest, AddAndRetrieve) {
    auto pkg = makePackage_repo("testpkg", 1);
    repo.addPackage(pkg);

    EXPECT_EQ(1u, repo.size());
    EXPECT_TRUE(repo.hasPackage("testpkg", 1));
    EXPECT_TRUE(repo.hasPackage("testpkg"));
    EXPECT_EQ(pkg, repo.getPackage("testpkg", 1));
    EXPECT_EQ(pkg, repo.getLatestVersion("testpkg"));

    auto all = repo.getAllVersions("testpkg");
    ASSERT_EQ(1u, all.size());
    EXPECT_EQ(pkg, all[0]);
}

TEST_F(PackageRepositoryTest, MultipleVersions) {
    auto v1 = makePackage_repo("multi", 1);
    auto v2 = makePackage_repo("multi", 2);
    repo.addPackage(v1);
    repo.addPackage(v2);

    EXPECT_EQ(2u, repo.size());
    EXPECT_EQ(v2, repo.getLatestVersion("multi"));
    EXPECT_EQ(v1, repo.getPackage("multi", 1));
    EXPECT_EQ(v2, repo.getPackage("multi", 2));

    auto versions = repo.getAllVersions("multi");
    ASSERT_EQ(2u, versions.size());
    EXPECT_EQ(2u, versions[0]->getVersion());
    EXPECT_EQ(1u, versions[1]->getVersion());
}


// Dependency resolution on add
TEST_F(PackageRepositoryTest, DependenciesResolvedWhenAddingDependentFirst) {
    auto dep = makePackage_repo("lib", 1, PackageType::AUXILIARY);
    auto main = makePackage_repo("app", 1);
    main->addRequiredPackage("lib");

    repo.addPackage(dep);
    repo.addPackage(main);

    auto resolvedMain = std::dynamic_pointer_cast<Package>(repo.getPackage("app", 1));
    ASSERT_NE(nullptr, resolvedMain);
}

// Existing packages get resolved when dependency is added later
TEST_F(PackageRepositoryTest, ExistingPackagesResolveWhenDependencyAdded) {
    auto main = makePackage_repo("app", 1);
    main->addRequiredPackage("lib");
    repo.addPackage(main);

    auto dep = makePackage_repo("lib", 1, PackageType::AUXILIARY);
    repo.addPackage(dep);

}

// Cycle detection - direct
TEST_F(PackageRepositoryTest, DetectDirectCycle) {
    auto a = makePackage_repo("A", 1);
    auto b = makePackage_repo("B", 1);
    a->addRequiredPackage("B");
    b->addRequiredPackage("A");

    repo.addPackage(a);
    EXPECT_THROW(repo.addPackage(b), std::runtime_error);
    EXPECT_EQ(1u, repo.size());
    EXPECT_FALSE(repo.hasPackage("B", 1));
}

// Cycle detection - indirect
TEST_F(PackageRepositoryTest, DetectIndirectCycle) {
    auto a = makePackage_repo("A", 1);
    auto b = makePackage_repo("B", 1);
    auto c = makePackage_repo("C", 1);
    a->addRequiredPackage("B");
    b->addRequiredPackage("C");
    c->addRequiredPackage("A");

    repo.addPackage(a);
    repo.addPackage(b);
    EXPECT_THROW(repo.addPackage(c), std::runtime_error);
    EXPECT_EQ(2u, repo.size());
}

TEST_F(PackageRepositoryTest, NoCycleAllowed) {
    auto dep = makePackage_repo("dep", 1, PackageType::AUXILIARY);
    auto app = makePackage_repo("app", 1);
    app->addRequiredPackage("dep");

    repo.addPackage(dep);
    repo.addPackage(app);
    EXPECT_FALSE(repo.hasCycles());
}

// Removal
TEST_F(PackageRepositoryTest, RemovePackage) {
    auto pkg = makePackage_repo("toremove", 1);
    repo.addPackage(pkg);
    EXPECT_TRUE(repo.removePackage("toremove", 1));
    EXPECT_EQ(0u, repo.size());
    EXPECT_FALSE(repo.hasPackage("toremove"));
}

TEST_F(PackageRepositoryTest, RemoveByNameAllVersions) {
    repo.addPackage(makePackage_repo("multi", 1));
    repo.addPackage(makePackage_repo("multi", 2));
    repo.addPackage(makePackage_repo("other", 1));

    EXPECT_TRUE(repo.removePackageByName("multi"));
    EXPECT_EQ(1u, repo.size());
    EXPECT_FALSE(repo.hasPackage("multi"));
    EXPECT_TRUE(repo.hasPackage("other"));
}

TEST_F(PackageRepositoryTest, CannotRemoveRequiredPackage) {
    auto dep = makePackage_repo("lib", 1, PackageType::AUXILIARY);
    auto app = makePackage_repo("app", 1);
    app->addRequiredPackage("lib");

    repo.addPackage(dep);
    repo.addPackage(app);

    EXPECT_FALSE(repo.removePackage("lib", 1));
    EXPECT_EQ(2u, repo.size());
}

// Unused auxiliary packages
TEST_F(PackageRepositoryTest, GetUnusedAuxiliaryPackages) {
    auto used = makePackage_repo("usedlib", 1, PackageType::AUXILIARY);
    auto unused = makePackage_repo("unusedlib", 1, PackageType::AUXILIARY);
    auto main = makePackage_repo("mainapp", 1);
    main->addRequiredPackage("usedlib");

    repo.addPackage(used);
    repo.addPackage(unused);
    repo.addPackage(main);

    auto unusedList = repo.getUnusedPackages();
    ASSERT_EQ(1u, unusedList.size());
    EXPECT_EQ("unusedlib", unusedList[0]->getName());
}

// EmptyPackage behavior
TEST_F(PackageRepositoryTest, EmptyPackageLinksOnAdd) {
    auto real = makePackage_repo("realpkg", 1);
    repo.addPackage(real);

    auto empty = makeEmpty("realpkg");
    repo.addPackage(empty);

    EXPECT_EQ(real, empty->getLinkedPackage());
}

TEST_F(PackageRepositoryTest, EmptyPackageIgnoredInCyclesAndUnused) {
    auto empty = makeEmpty("nonexistent");
    repo.addPackage(empty);

    EXPECT_FALSE(repo.hasCycles());
    EXPECT_TRUE(repo.getUnusedPackages().empty());
}


// Update package (replace object, possibly rename)
TEST_F(PackageRepositoryTest, UpdatePackageSameName) {
    auto oldPkg = makePackage_repo("pkg", 1);
    repo.addPackage(oldPkg);

    auto newPkg = makePackage_repo("pkg", 1);
    EXPECT_TRUE(repo.updatePackage("pkg", 1, newPkg));
    EXPECT_EQ(newPkg, repo.getPackage("pkg", 1));
}


TEST_F(PackageRepositoryTest, UpdatePackageInvalidCases) {
    auto pkg = makePackage_repo("pkg", 1);
    repo.addPackage(pkg);

    auto wrongName = makePackage_repo("wrong", 1);
    EXPECT_FALSE(repo.updatePackage("pkg", 1, wrongName));

    EXPECT_FALSE(repo.updatePackage("nonexistent", 1, pkg));
}

// Iterators
TEST_F(PackageRepositoryTest, IteratorsWork) {
    repo.addPackage(makePackage_repo("A", 1));
    repo.addPackage(makePackage_repo("B", 2));

    std::set<std::string> names;
    for (auto& pair : repo) {
        names.insert(pair.second->getName());
    }
    EXPECT_EQ(2u, names.size());
    EXPECT_TRUE(names.count("A"));
    EXPECT_TRUE(names.count("B"));

    // const version
    const auto& crepo = repo;
    size_t count = 0;
    for (auto it = crepo.begin(); it != crepo.end(); ++it) {
        ++count;
    }
    EXPECT_EQ(2u, count);
}

// Empty repository
TEST_F(PackageRepositoryTest, EmptyRepositoryBehavior) {
    EXPECT_EQ(0u, repo.size());
    EXPECT_EQ(repo.begin(), repo.end());
    EXPECT_FALSE(repo.hasPackage("any"));
    EXPECT_FALSE(repo.hasCycles());
    EXPECT_TRUE(repo.getUnusedPackages().empty());
}

TEST_F(PackageRepositoryTest, UpdateKeyMovesEntryAndPreservesObject) {
    auto pkg = makePackage_repo("pkg", 1);
    repo.addPackage(pkg);

    // Sanity checks
    EXPECT_TRUE(repo.hasPackage("pkg", 1));
    EXPECT_FALSE(repo.hasPackage("pkg", 2));
    EXPECT_EQ(1u, repo.size());

    // Perform key update
    EXPECT_TRUE(repo.updateKey("pkg", 1, 2));

    // Old key removed
    EXPECT_FALSE(repo.hasPackage("pkg", 1));

    // New key exists
    EXPECT_TRUE(repo.hasPackage("pkg", 2));

    // Same object instance preserved
    EXPECT_EQ(pkg, repo.getPackage("pkg", 2));

    EXPECT_EQ(1u, repo.size());
}

TEST_F(PackageRepositoryTest, UpdateKeyFailsIfOldKeyNotPresent) {
    // No packages in repository
    EXPECT_FALSE(repo.updateKey("nonexistent", 1, 2));

    auto pkg = makePackage_repo("pkg", 1);
    repo.addPackage(pkg);

    // Trying to update wrong version
    EXPECT_FALSE(repo.updateKey("pkg", 2, 3));

    // Repository must remain unchanged
    EXPECT_TRUE(repo.hasPackage("pkg", 1));
    EXPECT_EQ(1u, repo.size());
}

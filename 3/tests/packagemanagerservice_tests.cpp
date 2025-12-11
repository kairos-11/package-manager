// tests/PackageManagerService_test.cpp
#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>
#include <memory>

#include "../src/model/services/PackageManagerService.h"
#include "../src/model/entities/Package.h"
#include "../src/model/entities/EmptyPackage.h"
#include "../src/model/repository/PackageRepository.h"

static std::shared_ptr<Package> makePackage(
    PackageType t, const std::string& name,
    const std::string& publisher, size_t lastVer, size_t curVer,
    const std::vector<std::string>& deps = {},
    bool installed = false)
{
    return std::make_shared<Package>(
        t,
        name,
        publisher,
        lastVer,
        curVer,
        deps,
        std::vector<std::shared_ptr<IPackageBase>>{},
        installed
    );
}

TEST(PackageManagerService, AddAndGetPackage) {
    PackageManagerService svc;
    auto p = makePackage(PackageType::MAIN, "A", "Pub", 2, 1);
    ASSERT_TRUE(svc.addPackage(p));
    auto res = svc.getPackageInfo("A");
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->getName(), "A");
    EXPECT_EQ(res->getVersion(), 1);
}

TEST(PackageManagerService, InstallSimplePackage) {
    PackageManagerService svc;
    auto p = makePackage(PackageType::MAIN, "A", "Pub", 1, 1);
    svc.addPackage(p);
    EXPECT_NO_THROW({
        EXPECT_TRUE(svc.installPackage("A"));
    });
    auto info = svc.getPackageInfo("A");
    ASSERT_TRUE(info->isInstalled());
}

TEST(PackageManagerService, InstallWithMissingDependencyThrows) {
    PackageManagerService svc;
    auto main = makePackage(PackageType::MAIN, "Main", "P", 1, 1, {"Aux"});
    svc.addPackage(main);
    EXPECT_THROW({
        svc.installPackage("Main");
    }, std::runtime_error);
}

TEST(PackageManagerService, InstallWithDependencyResolves) {
    PackageManagerService svc;
    auto aux = makePackage(PackageType::AUXILIARY, "Aux", "P", 1, 1);
    auto main = makePackage(PackageType::MAIN, "Main", "P", 1, 1, {"Aux"});
    svc.addPackage(aux);
    svc.addPackage(main);

    EXPECT_NO_THROW(svc.installPackage("Main"));
    auto a = svc.getPackageInfo("Aux");
    auto m = svc.getPackageInfo("Main");
    ASSERT_TRUE(a->isInstalled());
    ASSERT_TRUE(m->isInstalled());
}

TEST(PackageManagerService, EmptyPackageResolvesWhenLinkedExistsOnAdd) {
    PackageManagerService svc;
    auto linked = makePackage(PackageType::AUXILIARY, "LibX", "P", 3, 2);
    svc.addPackage(linked);

    auto empty = std::make_shared<EmptyPackage>("LibX");
    EXPECT_TRUE(svc.addPackage(empty));
    auto got = svc.getPackageInfo(empty->getName(), empty->getVersion());
    auto all = svc.getAllPackages();
    bool foundEmpty = false;
    for (auto &p : all) {
        if (p->getType() == PackageType::EMPTY) {
            auto e = std::dynamic_pointer_cast<EmptyPackage>(p);
            ASSERT_NE(e, nullptr);
            EXPECT_EQ(e->getLinkedPackageName(), std::string("LibX"));
            EXPECT_NE(e->getLinkedPackage(), nullptr);
            foundEmpty = true;
        }
    }
    EXPECT_TRUE(foundEmpty);
}

TEST(PackageManagerService, InstallEmptyPackageResolvesAndInstallsLinked) {
    PackageManagerService svc;
    auto lib = makePackage(PackageType::MAIN, "Lib", "P", 2, 1);
    svc.addPackage(lib);

    auto empty = std::make_shared<EmptyPackage>("Lib");
    svc.addPackage(empty);

    EXPECT_NO_THROW(svc.installPackage(empty->getName()));
    auto l = svc.getPackageInfo("Lib");
    ASSERT_TRUE(l->isInstalled());
}

TEST(PackageManagerService, UninstallRemovesAuxIfNotReferenced) {
    PackageManagerService svc;
    auto aux = makePackage(PackageType::AUXILIARY, "Aux", "P", 1, 1);
    auto main = makePackage(PackageType::MAIN, "Main", "P", 1, 1, {"Aux"});

    svc.addPackage(aux);
    svc.addPackage(main);

    svc.installPackage("Main");

    EXPECT_NO_THROW(svc.uninstallPackage("Main", true));
    EXPECT_FALSE(svc.getPackageInfo("Main")->isInstalled());
    EXPECT_FALSE(svc.getPackageInfo("Aux")->isInstalled());
}

TEST(PackageManagerService, UninstallWithKeepAuxiliaryLeavesAux) {
    PackageManagerService svc;
    auto aux = makePackage(PackageType::AUXILIARY, "Aux", "P", 1, 1);
    auto main = makePackage(PackageType::MAIN, "Main", "P", 1, 1, {"Aux"});

    svc.addPackage(aux);
    svc.addPackage(main);
    svc.installPackage("Main");

    EXPECT_NO_THROW(svc.uninstallPackage("Main", false));
    EXPECT_FALSE(svc.getPackageInfo("Main")->isInstalled());
    EXPECT_TRUE(svc.getPackageInfo("Aux")->isInstalled());
}

TEST(PackageManagerService, UpdateSystemUpdatesPackages) {
    PackageManagerService svc;
    auto p1 = makePackage(PackageType::MAIN, "A", "P", 5, 1);
    svc.addPackage(p1);
    svc.installPackage("A");

    auto updates = svc.updateSystem();
    ASSERT_EQ(updates.size(), 1);
    EXPECT_NE(updates[0].find("A updated from v1 to v5"), std::string::npos);
}

TEST(PackageManagerService, AddPackageReturnsFalseForNull) {
    PackageManagerService svc;
    std::shared_ptr<IPackageBase> nullpkg;
    EXPECT_FALSE(svc.addPackage(nullpkg));
}

TEST(PackageManagerService, RemovePackageConstraints) {
    PackageManagerService svc;
    auto aux = makePackage(PackageType::AUXILIARY, "Aux", "P", 1, 1);
    auto main = makePackage(PackageType::MAIN, "Main", "P", 1, 1, {"Aux"});
    svc.addPackage(aux);
    svc.addPackage(main);

    svc.installPackage("Main");
    EXPECT_THROW(svc.removePackage("Main", 1), std::runtime_error);

    svc.uninstallPackage("Main", true);
    EXPECT_THROW(svc.removePackage("Aux", 1), std::runtime_error);
}

TEST(PackageManagerService, UpdatePackageWorks) {
    PackageManagerService svc;
    auto p = makePackage(PackageType::MAIN, "Up", "P", 3, 1);
    svc.addPackage(p);
    svc.installPackage("Up");

    EXPECT_TRUE(svc.updatePackage("Up"));
    EXPECT_FALSE(svc.updatePackage("Up"));
}

TEST(PackageManagerService, SplitAuxiliaryPackageAndMergeErrors) {
    PackageManagerService svc;
    auto aux = makePackage(PackageType::AUXILIARY, "Aux", "P", 2, 1);
    svc.addPackage(aux);

    auto parts = svc.splitAuxiliaryPackage("Aux", 3);
    ASSERT_EQ(parts.size(), 3);
    EXPECT_EQ(parts[0]->getType(), PackageType::AUXILIARY);

    EXPECT_THROW(svc.mergePackages({}, "New"), std::invalid_argument);

    EXPECT_THROW(svc.mergePackages({"NoSuch"}, "Merged"), std::runtime_error);

    auto m = makePackage(PackageType::MAIN, "M", "P", 1, 1);
    svc.addPackage(m);
    EXPECT_THROW(svc.mergePackages({"M", "Aux"}, "Merged"), std::runtime_error);
}

TEST(PackageManagerService, LoadSaveRoundtripAndEmptyLinkResolving) {
    PackageManagerService svc;
    auto a = makePackage(PackageType::MAIN, "A", "P", 2, 1);
    auto aux = makePackage(PackageType::AUXILIARY, "Aux", "P", 1, 1);
    svc.addPackage(a);
    svc.addPackage(aux);

    auto e = std::make_shared<EmptyPackage>("A");
    svc.addPackage(e);

    // save to temp file
    std::string fname = "/tmp/pkgsvc_test.txt";
    ASSERT_NO_THROW(svc.saveToFile(fname));

    // load to a new service - it should parse and resolve
    PackageManagerService svc2;
    ASSERT_NO_THROW(svc2.loadFromFile(fname));

    auto all = svc2.getAllPackages();
    EXPECT_GE(all.size(), 2u);

    // find empty and ensure its linked is resolved
    bool foundEmpty = false;
    for (auto &p : all) {
        if (p->getType() == PackageType::EMPTY) {
            auto ep = std::dynamic_pointer_cast<EmptyPackage>(p);
            ASSERT_NE(ep, nullptr);
            if (!ep->getLinkedPackageName().empty()) {
                if (ep->getLinkedPackage() != nullptr) {
                    foundEmpty = true;
                }
            }
        }
    }
    std::remove(fname.c_str());
    EXPECT_TRUE(foundEmpty);
}


TEST(PackageManagerService, UninstallNonexistentReturnsFalse) {
    PackageManagerService svc;
    EXPECT_FALSE(svc.uninstallPackage("Nope", true));
}


#ifndef PACKAGECONTROLLER_H
#define PACKAGECONTROLLER_H

#include "../model/services/PackageManagerService.h"
#include <string>
#include <vector>
#include <memory>

class PackageController {
private:
    PackageManagerService service;

public:
    PackageController() = default;


    bool addPackage(std::shared_ptr<IPackageBase> package) {
        return service.addPackage(package);
    }

    bool removePackage(const std::string& name, size_t version) {
        return service.removePackage(name, version);
    }

    bool removePackage(const std::string& name) {
        return service.removePackage(name);
    }


    bool install(const std::string& name) {
        return service.installPackage(name);
    }

    bool install(const std::string& name, size_t version) {
        return service.installPackage(name, version);
    }

    bool uninstall(const std::string& name) {
        return service.uninstallPackage(name, true);
    }

    bool uninstall(const std::string& name, size_t version) {
        return service.uninstallPackage(name, version, true);
    }


    std::vector<std::shared_ptr<IPackageBase>>
    splitAux(const std::string& name, int count) {
        return service.splitAuxiliaryPackage(name, count);
    }

    std::shared_ptr<IPackageBase>
    merge(const std::vector<std::string>& names, const std::string& newName) {
        return service.mergePackages(names, newName);
    }


    bool updatePackage(const std::string& name) {
        return service.updatePackage(name);
    }

    bool updatePackage(const std::string& name, size_t version) {
        return service.updatePackage(name, version);
    }

    std::vector<std::string> updateSystem() {
        return service.updateSystem();
    }


    bool load(const std::string& filename) {
        return service.loadFromFile(filename);
    }

    bool save(const std::string& filename) {
        return service.saveToFile(filename);
    }


    std::vector<std::shared_ptr<IPackageBase>> getAll() const {
        return service.getAllPackages();
    }

    std::vector<std::shared_ptr<IPackageBase>> getInstalled() const {
        return service.getInstalledPackages();
    }

    std::shared_ptr<IPackageBase> getInfo(const std::string& name) const {
        return service.getPackageInfo(name);
    }

    std::shared_ptr<IPackageBase> getInfo(const std::string& name, size_t version) const {
        return service.getPackageInfo(name, version);
    }


    void cleanAux() {
        service.cleanUnusedAuxiliaryPackages();
    }
};

#endif // PACKAGECONTROLLER_H

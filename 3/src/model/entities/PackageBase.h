#ifndef PACKAGEBASE_H
#define PACKAGEBASE_H

#include "../interfaces/IPackageBase.h"
#include "../interfaces/IPackageWithDependencies.h"
#include <vector>
#include <string>
#include <memory>

class PackageBase : public IPackageWithDependencies {
protected:
    std::string name;
    size_t version;
    PackageType type;
    bool installed;
    std::vector<std::string> requiredPackageNames;
    std::vector<std::shared_ptr<IPackageBase>> requiredPackageObjects;

public:
    PackageBase() : name(""), version(0), type(PackageType::AUXILIARY), installed(false) {}
    
    PackageBase(const std::string& name, size_t version, PackageType type = PackageType::AUXILIARY)
        : name(name), version(version), type(type), installed(false) {}

    // Methods from IPackageBase
    PackageType getType() const override {
        return type;
    }

    std::string getName() const override {
        return name;
    }

    size_t getVersion() const override {
        return version;
    }

    bool isInstalled() const override {
        return installed;
    }

    void setType(PackageType packageType) override {
        type = packageType;
    }

    void setInstalled(bool installed) override {
        this->installed = installed;
    }

    // Methods from IPackageWithDependencies
    std::vector<std::string> getRequiredPackageNames() const override {
        return requiredPackageNames;
    }

    std::vector<std::shared_ptr<IPackageBase>> getRequiredPackageObjects() const override {
        return requiredPackageObjects;
    }

    void setRequiredPackageNames(const std::vector<std::string>& packages) override {
        requiredPackageNames = packages;
    }

    void setRequiredPackageObjects(const std::vector<std::shared_ptr<IPackageBase>>& packages) override {
        requiredPackageObjects = packages;
    }

    void addRequiredPackage(std::shared_ptr<IPackageBase> package) override {
        if (package) {
            requiredPackageObjects.push_back(package);
            requiredPackageNames.push_back(package->getName());
        }
    }

    void removeRequiredPackage(const std::string& packageName) override {
        // Remove from both vectors
        for (auto it = requiredPackageNames.begin(); it != requiredPackageNames.end(); ++it) {
            if (*it == packageName) {
                size_t index = std::distance(requiredPackageNames.begin(), it);
                requiredPackageNames.erase(it);
                
                if (index < requiredPackageObjects.size()) {
                    requiredPackageObjects.erase(requiredPackageObjects.begin() + index);
                }
                break;
            }
        }
    }
};

#endif // PACKAGEBASE_H
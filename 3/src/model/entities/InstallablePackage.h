#ifndef INSTALLABLEPACKAGE_H
#define INSTALLABLEPACKAGE_H

#include "../interfaces/IPackageBase.h"
#include "../interfaces/IPackageWithDependencies.h"
#include "../interfaces/IPackageInstallable.h"
#include <vector>
#include <string>
#include <memory>

class InstallablePackage : public IPackageWithDependencies, public IPackageInstallable {
private:
    std::string name;
    std::string fileName;
    std::string publisher;
    size_t version;
    size_t lastVersion;
    size_t installedVersion;
    PackageType type;
    bool installed;
    std::vector<std::string> requiredPackageNames;
    std::vector<std::shared_ptr<IPackageBase>> requiredPackageObjects;

public:
    InstallablePackage() 
        : name(""), fileName(""), publisher(""), version(0), 
          lastVersion(0), installedVersion(0), type(PackageType::MAIN), installed(false) {}
    
    InstallablePackage(const std::string& name, const std::string& fileName, size_t version, PackageType type = PackageType::MAIN)
        : name(name), fileName(fileName), version(version), lastVersion(version), installedVersion(0),
          type(type), installed(false) {}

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
        if (installed) {
            this->installedVersion = this->version;
        }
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

    // Methods from IPackageInstallable
    std::string getFileName() const override {
        return fileName;
    }

    std::string getPublisher() const override {
        return publisher;
    }

    size_t getLastVersion() const override {
        return lastVersion;
    }

    size_t getInstalledVersion() const override {
        return installedVersion;
    }

    void setFileName(const std::string& fileName) override {
        this->fileName = fileName;
    }

    void setPublisher(const std::string& publisher) override {
        this->publisher = publisher;
    }

    void setLastVersion(size_t version) override {
        this->lastVersion = version;
    }

    void setInstalledVersion(size_t version) override {
        this->installedVersion = version;
    }
};

#endif // INSTALLABLEPACKAGE_H
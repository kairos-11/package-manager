#ifndef EMPTYPACKAGE_H
#define EMPTYPACKAGE_H

#include "../interfaces/IPackageBase.h"
#include "../interfaces/IEmptyPackage.h"
#include <string>
#include <memory>

class EmptyPackage : public IPackageBase, public IEmptyPackage {
private:
    std::shared_ptr<IPackageBase> linkedPackage;
    PackageType type;

public:
    EmptyPackage() : type(PackageType::EMPTY) {}
    EmptyPackage(std::shared_ptr<IPackageBase> linkedPackage)
        : linkedPackage(linkedPackage), type(PackageType::EMPTY) {}

    // Methods from IPackageBase
    PackageType getType() const override {
        return type;
    }

    std::string getName() const override {
        if (linkedPackage) {
            return linkedPackage->getName();
        }
        return "";
    }

    size_t getVersion() const override {
        if (linkedPackage) {
            return linkedPackage->getVersion();
        }
        return 0;
    }

    bool isInstalled() const override {
        return linkedPackage ? linkedPackage->isInstalled() : false;
    }

    void setType(PackageType packageType) override {
        type = packageType;
    }

    void setInstalled(bool installed) override {
        if (linkedPackage) {
            linkedPackage->setInstalled(installed);
        }
    }

    // Methods from IEmptyPackage
    std::shared_ptr<IPackageBase> getLinkedPackage() const override {
        return linkedPackage;
    }

    void setLinkedPackage(std::shared_ptr<IPackageBase> package) override {
        linkedPackage = package;
    }

    std::string getLinkedPackageName() const override {
        if (linkedPackage) {
            return linkedPackage->getName();
        }
        return "";
    }
};

#endif // EMPTYPACKAGE_H
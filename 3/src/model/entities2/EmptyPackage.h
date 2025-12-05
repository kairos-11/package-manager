#ifndef EMPTYPACKAGE_H
#define EMPTYPACKAGE_H

#include "interface/IPackageBase.h"
#include <string>
#include <stdexcept>
#include <memory>

class EmptyPackage : public IPackageBase{
private:
    std::shared_ptr<IPackageBase> linkedPackage;
    std::string linkedPackageName;
    const PackageType type = PackageType::EMPTY;

public:
    EmptyPackage();
    EmptyPackage(std::shared_ptr<IPackageBase> linkedPackage)
        : linkedPackage(linkedPackage) { linkedPackageName = linkedPackage->getName; }
    EmptyPackage(std::string linkedPackageName)
        : linkedPackageName(linkedPackageName), linkedPackage(nullptr){};

    // IPackageBase
    PackageType getType() const override {
        return type;
    }

    std::string getName() const override {
        return linkedPackageName;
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


    void setInstalled(bool installed) override {
        if (linkedPackage) {
            linkedPackage->setInstalled(installed);
        }
    }

    void input(std::istream& is, std::ostream& os) override {
        os << "Linked Package name:" << std::endl;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, linkedPackageName);
    }

    void output(std::ostream& os) override {
        os << "Package Type" << type << std::endl;
        os << "Linked Package name: " << linkedPackageName << std::endl;
        os << "Point to version" << linkedPackage.getVersion() << std::endl;
    }

    void load_file(std::istream& is){
        PackageType tmp;
        is >> tmp;
        if (tmp != PackageType::EMPTY){
            throw std::runtime_error("Trying to assign not EmptyPackage data to EmptyPackage");
        }
        is >> linkedPackageName;
    }

    void export_file(std::ostream& os){
        os << type << " ";
        os << linkedPackageName;
    }

    //
    std::shared_ptr<IPackageBase> getLinkedPackage() const {
        return linkedPackage;
    }

    void setLinkedPackage(std::shared_ptr<IPackageBase> package) {
        linkedPackage = package;
    }

    std::string getLinkedPackageName() const {
        return linkedPackageName;
    }
};

#endif // EMPTYPACKAGE_H
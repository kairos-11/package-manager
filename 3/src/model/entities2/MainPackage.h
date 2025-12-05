#pragma once

#include "interface/IPackageBase.h"
#include <string>
#include <stdexcept>
#include <memory>
#include <vector>

class Package : public IPackageBase{
private:
    const PackageType type = PackageType::MAIN;

    std::string name;
    std::string publisher;
    size_t lastVersion;
    size_t currentVersion;
    std::vector<std::string> requiredPackageNames;

    bool installed;

    std::vector<std::shared_ptr<IPackageBase>> requiredPackageObjects;

public:
    Package();
    Package(std::string name, std::string publisher, size_t lastVersion, size_t currentVersion, std::vector<std::string> names, std::vector<std::shared_ptr<IPackageBase>> objects, bool installed)
        : name(name), publisher(publisher), lastVersion(lastVersion), installed(installed),
          currentVersion(currentVersion), requiredPackageNames(names), requiredPackageObjects(objects) {};
    Package(std::string name, std::string publisher, size_t last, size_t current)
        : name(name), publisher(publisher), lastVersion(last), currentVersion(current), requiredPackageNames(nullptr), requiredPackageObjects(nullptr), installed(false)
        {};

    // IPackageBase
    PackageType getType() const override {
        return type;
    }

    std::string getName() const override {
        return name;
    }

    size_t getVersion() const override {
        return currentVersion;
    }

    bool isInstalled() const override {
        return installed;
    }

    void setInstalled(bool new_installed) override {
        installed = new_installed;
    }

    void input(std::istream& is, std::ostream& os) override {
        os << "Name:" << std::endl;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, name);
        os << "Publisher: " << std::endl;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, publisher);
        os << "Current version: " << std::endl;
        is >> currentVersion;
        os << "Last version: " << std::endl;
        is >> lastVersion;
        os << "Number of required packages: " << std::endl;
        size_t num;
        is >> num;
        while (num > 0){
            std::string requiredName;
            os << "Required package name: " << std::endl;
            is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::getline(is, requiredName);
            if (required)
            requiredPackageNames.push_back(requiredName);
        }
    }

    void output(std::ostream& os) override {
        os << "Package Type" << type << std::endl;
        os << "Linked Package name: " << linkedPackageName << std::endl;
        os << "Point to version" << linkedPackage.getVersion() << std::endl;
    }

    void load_file(std::istream& is){
        is >> type;
        if (type != PackageType::EMPTY){
            type = PackageType::EMPTY;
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

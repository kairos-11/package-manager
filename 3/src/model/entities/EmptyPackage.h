#ifndef EMPTYPACKAGE_H
#define EMPTYPACKAGE_H

#include "interface/IPackageBase.h"
#include <string>
#include <stdexcept>
#include <memory>
#include <limits>

class EmptyPackage : public IPackageBase {
private:
    std::shared_ptr<IPackageBase> linkedPackage;
    std::string linkedPackageName;
    const PackageType type = PackageType::EMPTY;

public:
    EmptyPackage() = default;
    explicit EmptyPackage(std::shared_ptr<IPackageBase> pkg)
        : linkedPackage(std::move(pkg))
    {
        if (!linkedPackage)
            throw std::runtime_error("EmptyPackage requires non-null linked package");

        linkedPackageName = linkedPackage->getName();
    }

    explicit EmptyPackage(const std::string& name)
        : linkedPackage(nullptr), linkedPackageName(name)
    {
    }

    PackageType getType() const override {
        return type;
    }

    std::string getName() const override {
        return linkedPackageName + " (Empty)";
    }

    size_t getVersion() const override {
        if (!linkedPackage)
            return 0;
        return linkedPackage->getVersion();
    }

    bool isInstalled() const override {
        return linkedPackage ? linkedPackage->isInstalled() : false;
    }

    void setInstalled(bool installed) override {
        if (linkedPackage)
            linkedPackage->setInstalled(installed);
    }

    void input(std::istream& is, std::ostream& os) override {
        os << "Linked package name: ";
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, linkedPackageName);
    }

    void output(std::ostream& os) override {
        os << "Package Type: EMPTY\n";
        os << "Linked Package: " << linkedPackageName << "\n";
        if (linkedPackage)
            os << "Linked Version: " << linkedPackage->getVersion() << "\n";
        else
            os << "Linked Version: <unknown>\n";
    }

    void load_file(std::istream& is) override {
        std::string line;
        while (std::getline(is, line)) {
            if (!line.empty()) {
                linkedPackageName = line;
                linkedPackage = nullptr; // will be resolved later by repository
                return;
            }
        }
        throw std::runtime_error("Unexpected EOF while reading EmptyPackage linkedPackageName");
    }

    void export_file(std::ostream& os) override {
        os << static_cast<int>(type) << std::endl;
        os << linkedPackageName << std::endl;
    }


    std::shared_ptr<IPackageBase> getLinkedPackage() const {
        return linkedPackage;
    }

    void setLinkedPackage(std::shared_ptr<IPackageBase> pkg) {
        linkedPackage = std::move(pkg);
    }

    std::string getLinkedPackageName() const {
        return linkedPackageName;
    }
};

#endif // EMPTYPACKAGE_H

#ifndef IEMPTYPACKAGE_H
#define IEMPTYPACKAGE_H

#include "IPackageBase.h"
#include <string>
#include <memory>

class IEmptyPackage {
public:
    virtual ~IEmptyPackage() = default;

    // Getters
    virtual std::shared_ptr<IPackageBase> getLinkedPackage() const = 0;

    // Setters
    virtual void setLinkedPackage(std::shared_ptr<IPackageBase> linkedPackage) = 0;

    // Get the name of the linked package (not the empty package's name)
    virtual std::string getLinkedPackageName() const = 0;
};

#endif // IEMPTYPACKAGE_H
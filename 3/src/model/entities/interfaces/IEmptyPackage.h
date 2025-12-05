#ifndef IEMPTYPACKAGE_H
#define IEMPTYPACKAGE_H

#include "IPackageBase.h"
#include <string>
#include <memory>

class IEmptyPackage {
public:
    virtual ~IEmptyPackage() = default;

    virtual std::shared_ptr<IPackageBase> getLinkedPackage() const = 0;

    virtual void setLinkedPackage(std::shared_ptr<IPackageBase> linkedPackage) = 0;

    virtual std::string getLinkedPackageName() const = 0;
};

#endif // IEMPTYPACKAGE_H
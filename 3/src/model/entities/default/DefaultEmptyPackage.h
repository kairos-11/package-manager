#ifndef DEFAULTEMPTYPACKAGE_H
#define DEFAULTEMPTYPACKAGE_H

#include "../interfaces/IEmptyPackage.h"
#include <string>
#include <memory>

class DefaultEmptyPackage : public IEmptyPackage {
protected:
    std::shared_ptr<IPackageBase> linkedPackage;

public:
    DefaultEmptyPackage();
    DefaultEmptyPackage(std::shared_ptr<IPackageBase> linkedPackage);
    virtual ~DefaultEmptyPackage() = default;

    std::shared_ptr<IPackageBase> getLinkedPackage() const override;
    void setLinkedPackage(std::shared_ptr<IPackageBase> linkedPackage) override;
    std::string getLinkedPackageName() const override;
};

#endif // DEFAULTEMPTYPACKAGE_H
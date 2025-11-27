#ifndef IPACKAGEWITHDEPENDENCIES_H
#define IPACKAGEWITHDEPENDENCIES_H

#include "IPackageBase.h"
#include <vector>
#include <string>
#include <memory>

class IPackageWithDependencies : public IPackageBase {
public:
    virtual ~IPackageWithDependencies() = default;

    virtual std::vector<std::string> getRequiredPackageNames() const = 0;
    virtual std::vector<std::shared_ptr<IPackageBase>> getRequiredPackageObjects() const = 0;


    virtual void setRequiredPackageNames(const std::vector<std::string>& packages) = 0;
    virtual void setRequiredPackageObjects(const std::vector<std::shared_ptr<IPackageBase>>& packages) = 0;


    virtual void addRequiredPackage(std::shared_ptr<IPackageBase> package) = 0;
    virtual void removeRequiredPackage(const std::string& packageName) = 0;
};

#endif // IPACKAGEWITHDEPENDENCIES_H
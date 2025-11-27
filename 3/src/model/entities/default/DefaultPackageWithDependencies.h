#ifndef DEFAULTPACKAGEWITHDEPENDENCIES_H
#define DEFAULTPACKAGEWITHDEPENDENCIES_H

#include "../interfaces/IPackageWithDependencies.h"
#include <vector>
#include <string>
#include <memory>

class DefaultPackageWithDependencies : public IPackageWithDependencies {
protected:
    std::vector<std::string> requiredPackageNames;
    std::vector<std::shared_ptr<IPackageBase>> requiredPackageObjects;

public:
    DefaultPackageWithDependencies();
    virtual ~DefaultPackageWithDependencies() = default;

    // IPackageWithDependencies methods
    std::vector<std::string> getRequiredPackageNames() const override;
    std::vector<std::shared_ptr<IPackageBase>> getRequiredPackageObjects() const override;
    void setRequiredPackageNames(const std::vector<std::string>& packages) override;
    void setRequiredPackageObjects(const std::vector<std::shared_ptr<IPackageBase>>& packages) override;
    void addRequiredPackage(std::shared_ptr<IPackageBase> package) override;
    void removeRequiredPackage(const std::string& packageName) override;
};

#endif // DEFAULTPACKAGEWITHDEPENDENCIES_H
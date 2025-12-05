#ifndef DEFAULTPACKAGEBASE_H
#define DEFAULTPACKAGEBASE_H

#include "../interfaces/IPackageBase.h"
#include <string>

class DefaultPackageBase : public IPackageBase {
protected:
    PackageType type;
    bool installed;

public:
    DefaultPackageBase();
    DefaultPackageBase(const std::string& name, PackageType type);
    virtual ~DefaultPackageBase() = default;

    PackageType getType() const override;
    std::string getName() const override;
    size_t getVersion() const override;
    bool isInstalled() const override;


    void setType(PackageType type) override;
    void setInstalled(bool installed) override;

};

#endif // DEFAULTPACKAGEBASE_H
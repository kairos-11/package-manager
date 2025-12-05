#ifndef PACKAGEREPOSITORY_H
#define PACKAGEREPOSITORY_H

#include "Table.h"
#include "../entities/interfaces/IPackageBase.h"
#include "../entities/interfaces/IPackageInstallable.h"
#include "../entities/interfaces/IPackageWithDependencies.h"
#include "../entities/interfaces/IEmptyPackage.h"
#include "../entities/EmptyPackage.h"
#include <vector>
#include <memory>

class PackageRepository {
private:
    Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>> packages;
    std::vector<std::shared_ptr<IPackageBase>> allPackages;  // Contains all packages including empty packages

public:
    PackageRepository();
    virtual ~PackageRepository() = default;

    virtual void addPackage(std::shared_ptr<IPackageBase> package);
    virtual bool removePackage(const std::string& fileName, size_t version);
    virtual bool removePackageByName(const std::string& fileName);

    virtual std::shared_ptr<IPackageBase> getPackage(const std::string& fileName, size_t version) const;
    virtual std::shared_ptr<IPackageBase> getLatestVersion(const std::string& fileName) const;
    virtual std::vector<std::shared_ptr<IPackageBase>> getAllVersions(const std::string& fileName) const;

    virtual bool hasPackage(const std::string& fileName, size_t version) const;
    virtual bool hasPackage(const std::string& fileName) const;

    virtual std::vector<std::shared_ptr<IPackageBase>> getAllPackages() const;

    virtual bool updatePackage(const std::string& fileName, size_t version, std::shared_ptr<IPackageBase> newPackage);

    virtual bool hasCycles() const;
    virtual std::vector<std::shared_ptr<IPackageBase>> getUnusedPackages() const;

    virtual size_t size() const;

    using iterator = Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>>::iterator;
    using const_iterator = Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>>::const_iterator;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
};

#endif // PACKAGEREPOSITORY_H
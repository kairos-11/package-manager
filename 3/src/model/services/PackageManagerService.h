#ifndef PACKAGEMANAGERSERVICE_H
#define PACKAGEMANAGERSERVICE_H

#include "../entities/interfaces/IPackageBase.h"
#include "../entities/interfaces/IPackageInstallable.h"
#include "../repository/PackageRepository.h"
#include <memory>
#include <vector>
#include <string>
#include <thread>
#include <mutex>

class PackageManagerService {
private:
    std::unique_ptr<PackageRepository<IPackageBase>> repository;
    static std::mutex cleanupMutex; // Mutex for thread safety during cleanup operation

public:
    PackageManagerService();
    virtual ~PackageManagerService() = default;

    // Package Manager Actions
    virtual void initializeWithPackages(const std::vector<std::string>& requiredPackages);
    virtual bool installPackage(const std::string& packageName, size_t version);
    virtual bool installPackage(const std::string& packageName); // Install latest version
    virtual bool uninstallPackage(const std::string& packageName, size_t version);
    virtual bool uninstallPackage(const std::string& packageName); // Uninstall latest version
    virtual void cleanUnusedAuxiliaryPackages();
    virtual std::vector<std::string> updateSystem();

    // Package Actions
    virtual bool addPackage(const std::string& name, const std::string& fileName,
                           const std::string& publisher, PackageType type, size_t version);
    virtual std::shared_ptr<IPackageBase> getPackageInfo(const std::string& packageName, size_t version) const;
    virtual std::shared_ptr<IPackageBase> getPackageInfo(const std::string& packageName) const; // latest version
    virtual bool removePackage(const std::string& packageName, size_t version);
    virtual bool removePackage(const std::string& packageName); // Remove latest version
    virtual bool updatePackage(const std::string& packageName, size_t version);
    virtual bool updatePackage(const std::string& packageName); // Update to latest version

    // Auxiliary Package Actions
    virtual std::vector<std::shared_ptr<IPackageBase>> splitAuxiliaryPackage(
        const std::string& packageName, int partsCount);

    // Regular Package Actions
    virtual std::shared_ptr<IPackageBase> mergePackages(
        const std::vector<std::string>& packageNames, const std::string& newName);

    // Getter for repository
    virtual PackageRepository<IPackageBase>* getRepository() const;
};

#endif // PACKAGEMANAGERSERVICE_H
#ifndef PACKAGEMANAGERSERVICE_H
#define PACKAGEMANAGERSERVICE_H

#include "../entities/interface/IPackageBase.h"
#include "../entities/Package.h"
#include "../entities/EmptyPackage.h"
#include "../repository/PackageRepository.h"
#include <memory>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <unordered_set>
#include <stdexcept>

class PackageManagerService {
private:
    std::unique_ptr<PackageRepository> repository;
    static std::mutex cleanupMutex;

    bool installPackageHelper(std::shared_ptr<IPackageBase> package, std::unordered_set<std::string>& installed) {
        if (!package) return false;
        
        std::string packageKey = package->getName() + "_" + std::to_string(package->getVersion());
        
        if (installed.find(packageKey) != installed.end()) {
            return true;
        }
        
        installed.insert(packageKey);
        
        if (package->getType() == PackageType::EMPTY) {
            if (auto emptyPkg = std::dynamic_pointer_cast<EmptyPackage>(package)) {
                auto linkedPkg = emptyPkg->getLinkedPackage();
                if (linkedPkg) {
                    return installPackageHelper(linkedPkg, installed);
                } else {
                    auto latestVersion = repository->getLatestVersion(emptyPkg->getLinkedPackageName());
                    if (latestVersion) {
                        emptyPkg->setLinkedPackage(latestVersion);
                        return installPackageHelper(latestVersion, installed);
                    }
                    throw std::runtime_error("Linked package doesnt exist");
                }
            }
        }
        
        if (auto concretePkg = std::dynamic_pointer_cast<Package>(package)) {
            const auto& requiredNames = concretePkg->getRequiredPackageNames();
            
            for (const auto& depName : requiredNames) {
                auto depPackage = repository->getLatestVersion(depName);
                if (depPackage && !depPackage->isInstalled()) {
                    if (!installPackageHelper(depPackage, installed)) {
                        return false;
                    }
                } else if (!depPackage){
                    throw std::runtime_error("Depended package " + depName + " doesnt exist");
                }
            }
        }
        
        package->setInstalled(true);
        return true;
    }
    
    bool uninstallPackageHelper(const std::string& packageName, size_t version, 
                               std::unordered_set<std::string>& uninstalled, bool removeAuxiliary) {
        
        std::string packageKey = packageName + "_" + std::to_string(version);
        
        if (uninstalled.find(packageKey) != uninstalled.end()) {
            return true;
        }
        
        auto package = repository->getPackage(packageName, version);
        if (!package) {
            return false;
        }
        
        
        uninstalled.insert(packageKey);
        
        if (package->getType() == PackageType::AUXILIARY && !removeAuxiliary) {
            return true;
        }
         
        if (package->getType() == PackageType::MAIN && removeAuxiliary) {
            if (auto concretePkg = std::dynamic_pointer_cast<Package>(package)) {
                const auto& requiredObjects = concretePkg->getRequiredPackageObjects();
                for (const auto& dep : requiredObjects) {
                    if (dep && dep->isInstalled()) {
                        if (!isPackageReferenced(dep->getName(), dep->getVersion(), packageName, version)) {
                            uninstallPackageHelper(dep->getName(), dep->getVersion(), uninstalled, removeAuxiliary);
                        }
                    }
                }
            }
        }
        package->setInstalled(false);
        
        return true;
    }

    void collectDependencies(std::shared_ptr<IPackageBase> package,
                           std::unordered_set<std::string>& dependencies) {
        if (!package) return;
        
        std::string packageKey = package->getName() + "_" + std::to_string(package->getVersion());
        
        if (dependencies.find(packageKey) != dependencies.end()) {
            return;
        }
        
        dependencies.insert(packageKey);
        
        if (auto concretePkg = std::dynamic_pointer_cast<Package>(package)) {
            const auto& requiredObjects = concretePkg->getRequiredPackageObjects();
            const auto& requiredNames = concretePkg->getRequiredPackageNames();
            
            for (const auto& dep : requiredObjects) {
                if (dep) {
                    collectDependencies(dep, dependencies);
                }
            }
            
            for (const auto& depName : requiredNames) {
                bool alreadyResolved = false;
                for (const auto& depObj : requiredObjects) {
                    if (depObj && depObj->getName() == depName) {
                        alreadyResolved = true;
                        break;
                    }
                }
                
                if (!alreadyResolved) {
                    auto depPackage = repository->getLatestVersion(depName);
                    if (depPackage) {
                        collectDependencies(depPackage, dependencies);
                    }
                }
            }
        }
    }

    bool isPackageReferenced(const std::string& packageName, size_t version,
                            const std::string& ignorePackage = "", size_t ignoreVersion = 0) const {
        auto allPackages = repository->getAllPackages();
        for (const auto& pkg : allPackages) {
            if (pkg->isInstalled() &&
                !(pkg->getName() == ignorePackage && pkg->getVersion() == ignoreVersion) &&
                !(pkg->getName() == packageName && pkg->getVersion() == version)) {  // Keep your original self-ignore if you want, but it's optional
                if (auto concretePkg = std::dynamic_pointer_cast<Package>(pkg)) {
                    const auto& requiredNames = concretePkg->getRequiredPackageNames();
                    if (std::find(requiredNames.begin(), requiredNames.end(), packageName) != requiredNames.end()) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

public:
    PackageManagerService() : repository(std::make_unique<PackageRepository>()) {}
    ~PackageManagerService() = default;

    void initializeWithPackages(const std::vector<std::string>& requiredPackages) {
        for (const auto& packageName : requiredPackages) {
            installPackage(packageName);
        }
    }
    
    bool installPackage(const std::string& packageName, size_t version) {
        auto package = repository->getPackage(packageName, version);
        if (!package) return false;
        
        std::unordered_set<std::string> installed;
        return installPackageHelper(package, installed);
    }

    bool installPackage(const std::string& packageName) {
        auto latestVersion = repository->getLatestVersion(packageName);
        if (!latestVersion) return false;
        
        return installPackage(packageName, latestVersion->getVersion());
    }

    bool uninstallPackage(const std::string& packageName, size_t version, bool removeAuxiliary = true) {
        std::unordered_set<std::string> uninstalled;
        return uninstallPackageHelper(packageName, version, uninstalled, removeAuxiliary);
    }

    bool uninstallPackage(const std::string& packageName, bool removeAuxiliary = true) {
        auto package = repository->getLatestVersion(packageName);
        if (!package) return false;
        
        return uninstallPackage(packageName, package->getVersion(), removeAuxiliary);
    }

    

    std::vector<std::string> updateSystem() {
        std::vector<std::string> updatedPackages;
        auto allPackages = repository->getAllPackages();
        
        for (const auto& pkg : allPackages) {
            if (pkg->isInstalled()) {
                if (auto concretePkg = std::dynamic_pointer_cast<Package>(pkg)) {
                    if (concretePkg->isUpdateAvailable()) {
                        std::string oldVersion = std::to_string(concretePkg->getCurrentVersion());
                        concretePkg->setCurrentVersion(concretePkg->getLastVersion());
                        std::string newVersion = std::to_string(concretePkg->getCurrentVersion());
                        
                        std::string updateInfo = concretePkg->getName() + 
                                                " updated from v" + oldVersion + 
                                                " to v" + newVersion;
                        updatedPackages.push_back(updateInfo);
                    }
                }
            }
        }
        
        return updatedPackages;
    }

    bool addPackage(std::shared_ptr<IPackageBase> package) {
        repository->addPackage(package);
        return true;
    }

    std::shared_ptr<IPackageBase> getPackageInfo(const std::string& packageName, size_t version) const {
        return repository->getPackage(packageName, version);
    }

    std::shared_ptr<IPackageBase> getPackageInfo(const std::string& packageName) const {
        return repository->getLatestVersion(packageName);
    }

    bool removePackage(const std::string& packageName, size_t version) {
        auto package = repository->getPackage(packageName, version);
        if (package && package->isInstalled()) {
            throw std::runtime_error("Cannot remove installed package");
        }
        
        auto allPackages = repository->getAllPackages();
        for (const auto& pkg : allPackages) {
            if (auto concretePkg = std::dynamic_pointer_cast<Package>(pkg)) {
                const auto& requiredNames = concretePkg->getRequiredPackageNames();
                if (std::find(requiredNames.begin(), requiredNames.end(), packageName) != requiredNames.end()) {
                    throw std::runtime_error("Cannot remove package that is required for another package");
                }
            }
        }
        
        return repository->removePackage(packageName, version);
    }

    bool removePackage(const std::string& packageName) {
        auto latest = repository->getLatestVersion(packageName);
        if (!latest) return false;
        
        return removePackage(packageName, latest->getVersion());
    }
    
    bool updatePackage(const std::string& packageName, size_t version) {
        auto package = repository->getPackage(packageName, version);
        if (!package) return false;
        
        if (auto concretePkg = std::dynamic_pointer_cast<Package>(package)) {
            if (concretePkg->isUpdateAvailable()) {
                concretePkg->setCurrentVersion(concretePkg->getLastVersion());
                return true;
            }
        }
        
        return false;
    }

    bool updatePackage(const std::string& packageName) {
        auto latest = repository->getLatestVersion(packageName);
        if (!latest) return false;
        
        return updatePackage(packageName, latest->getVersion());
    }

    std::vector<std::shared_ptr<IPackageBase>> splitAuxiliaryPackage(const std::string& packageName, int partsCount) {
        if (partsCount <= 1) {
            throw std::invalid_argument("Parts should be greater than 1");
        }
        
        auto package = repository->getLatestVersion(packageName);
        if (!package || package->getType() != PackageType::AUXILIARY) {
            throw std::runtime_error("Splitting package can be only Auxiliary");
        }
        
        std::vector<std::shared_ptr<IPackageBase>> result;
        
        if (auto concretePkg = std::dynamic_pointer_cast<Package>(package)) {
            std::string publisher = concretePkg->getPublisher();
            size_t version = concretePkg->getCurrentVersion();
            size_t lastVersion = concretePkg->getLastVersion();
            bool installed = concretePkg->isInstalled();
            auto requiredNames = concretePkg->getRequiredPackageNames();
            auto requiredObjects = concretePkg->getRequiredPackageObjects();

            for (int i = 0; i < partsCount; i++) {
                std::string newName = packageName + "_part" + std::to_string(i + 1);
                
                auto splitPkg = std::make_shared<Package>(
                    PackageType::AUXILIARY,
                    newName,
                    publisher,
                    lastVersion,
                    version,
                    requiredNames,
                    requiredObjects,
                    installed
                );
                
                if (addPackage(splitPkg)) {
                    result.push_back(splitPkg);
                }
            }
        }
        
        return result;
    }

    std::shared_ptr<IPackageBase> mergePackages(
        const std::vector<std::string>& packageNames, const std::string& newName) {
        
        if (packageNames.empty()) {
            throw std::invalid_argument("No packages given");
        }
        
        std::vector<std::shared_ptr<IPackageBase>> packagesToMerge;
        std::unordered_set<std::string> allDependencies;
        std::string publisher = "";
        size_t maxVersion = 0;
        bool installed = true;
        
        for (const auto& name : packageNames) {
            auto pkg = repository->getLatestVersion(name);

            if (!pkg) {
                throw std::runtime_error("Package not found: " + name);
            }
            
            if (pkg->getType() == PackageType::EMPTY) {
                throw std::runtime_error("Empty package cannot be merged");
            }
            
            packagesToMerge.push_back(pkg);
        }
        
        PackageType mergedType = packagesToMerge[0]->getType();
        
        for (const auto& pkg : packagesToMerge) {
            if (pkg->getType() != mergedType) {
                throw std::runtime_error("Given packages are different type");
            }
            
            if (auto concretePkg = std::dynamic_pointer_cast<Package>(pkg)) {
                if (publisher.empty() && !concretePkg->getPublisher().empty()) {
                    publisher = concretePkg->getPublisher();
                }
                
                maxVersion = std::max(maxVersion, concretePkg->getCurrentVersion());
                
                if (!concretePkg->isInstalled()) {
                    installed = false;
                }
                
                const auto& deps = concretePkg->getRequiredPackageNames();
                allDependencies.insert(deps.begin(), deps.end());
            }
        }
        
        std::vector<std::string> mergedDependencies(allDependencies.begin(), allDependencies.end());
        
        auto mergedPackage = std::make_shared<Package>(
            mergedType,
            newName,
            publisher.empty() ? "MergedPublisher" : publisher,
            maxVersion,  // Last version
            maxVersion,  // Current version
            mergedDependencies,
            std::vector<std::shared_ptr<IPackageBase>>{},
            installed
        );
        
        if (addPackage(mergedPackage)) {
            return mergedPackage;
        }
        
        return nullptr;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        auto next_non_empty_line = [&](std::string &out) -> bool {
            while (std::getline(file, out)) {
                if (!out.empty()) return true;
            }
            return false;
        };

        try {
            std::vector<std::shared_ptr<IPackageBase>> loadedPackages;

            std::string line;
            while (next_non_empty_line(line)) {
                // parse type
                int typeInt = 0;
                try {
                    typeInt = std::stoi(line);
                } catch (...) {
                    throw std::runtime_error("Invalid type value while parsing file: " + line);
                }
                PackageType type = static_cast<PackageType>(typeInt);

                if (type == PackageType::EMPTY) {
                    std::string linkedName;
                    if (!next_non_empty_line(linkedName)) {
                        throw std::runtime_error("Unexpected end of file while reading EmptyPackage linked name");
                    }
                    auto emptyPkg = std::make_shared<EmptyPackage>(linkedName);
                    emptyPkg->setLinkedPackage(nullptr);
                    loadedPackages.push_back(emptyPkg);
                } else {
                    std::string name;
                    if (!next_non_empty_line(name)) throw std::runtime_error("Unexpected EOF reading package name");

                    std::string publisher;
                    if (!next_non_empty_line(publisher)) throw std::runtime_error("Unexpected EOF reading package publisher");

                    std::string curVerLine;
                    if (!next_non_empty_line(curVerLine)) throw std::runtime_error("Unexpected EOF reading currentVersion");
                    size_t currentVersion = static_cast<size_t>(std::stoull(curVerLine));

                    std::string lastVerLine;
                    if (!next_non_empty_line(lastVerLine)) throw std::runtime_error("Unexpected EOF reading lastVersion");
                    size_t lastVersion = static_cast<size_t>(std::stoull(lastVerLine));

                    std::string installedLine;
                    if (!next_non_empty_line(installedLine)) throw std::runtime_error("Unexpected EOF reading installed flag");
                    bool installed = (installedLine == "1");

                    std::string numReqLine;
                    if (!next_non_empty_line(numReqLine)) throw std::runtime_error("Unexpected EOF reading numRequirements");
                    size_t numRequirements = static_cast<size_t>(std::stoull(numReqLine));

                    std::vector<std::string> requiredNames;
                    requiredNames.reserve(numRequirements);
                    for (size_t i = 0; i < numRequirements; ++i) {
                        std::string req;
                        if (!next_non_empty_line(req)) throw std::runtime_error("Unexpected EOF reading dependency name");
                        requiredNames.push_back(req);
                    }

                    auto pkg = std::make_shared<Package>(
                        type,
                        name,
                        publisher,
                        lastVersion,
                        currentVersion,
                        requiredNames,
                        std::vector<std::shared_ptr<IPackageBase>>{}, // will resolve objects later
                        installed
                    );
                    loadedPackages.push_back(pkg);
                }
            }

            for (auto &p : loadedPackages) {
                repository->addPackage(p);
            }

            auto allPackages = repository->getAllPackages();
            for (const auto& pkg : allPackages) {
                if (auto concretePkg = std::dynamic_pointer_cast<Package>(pkg)) {
                    const auto& requiredNames = concretePkg->getRequiredPackageNames();
                    for (const auto& reqName : requiredNames) {
                        try {
                            auto reqPackage = repository->getLatestVersion(reqName);
                            if (reqPackage) {
                                concretePkg->resolveRequiredPackage(reqName, reqPackage);
                            }
                        } catch (...) {
                        }
                    }
                } else if (auto emptyPkg = std::dynamic_pointer_cast<EmptyPackage>(pkg)) {
                    const std::string& linkedName = emptyPkg->getLinkedPackageName();
                    if (!linkedName.empty()) {
                        try {
                            auto linked = repository->getLatestVersion(linkedName);
                            if (linked) emptyPkg->setLinkedPackage(linked);
                        } catch (...) {
                        }
                    }
                }
            }

            return true;
        } catch (const std::exception& e) {
            throw std::runtime_error("Error loading from file '" + filename + "': " + e.what());
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot create file: " + filename);
        }

        try {
            auto allPackages = repository->getAllPackages();

            bool first = true;
            for (const auto& pkg : allPackages) {
                if (!first) file << std::endl;
                first = false;

                PackageType t = pkg->getType();
                file << static_cast<int>(t) << std::endl;

                if (t == PackageType::EMPTY) {
                    if (auto emptyPkg = std::dynamic_pointer_cast<EmptyPackage>(pkg)) {
                        file << emptyPkg->getLinkedPackageName() << std::endl;
                    } else {
                        file << std::endl;
                    }
                } else {
                    if (auto p = std::dynamic_pointer_cast<Package>(pkg)) {
                        file << p->getName() << std::endl;
                        file << p->getPublisher() << std::endl;
                        file << p->getCurrentVersion() << std::endl;
                        file << p->getLastVersion() << std::endl;
                        file << (p->isInstalled() ? 1 : 0) << std::endl;
                        const auto& deps = p->getRequiredPackageNames();
                        file << deps.size() << std::endl;
                        for (const auto& d : deps) file << d << std::endl;
                    } else {
                        file << "UNKNOWN" << std::endl; // name
                        file << "" << std::endl;        // publisher
                        file << 0 << std::endl;         // currentVer
                        file << 0 << std::endl;         // lastVer
                        file << 0 << std::endl;         // installed
                        file << 0 << std::endl;         // deps count
                    }
                }
            }

            return true;
        } catch (const std::exception& e) {
            throw std::runtime_error("Error saving to file '" + filename + "': " + e.what());
        }
    }

    
    PackageRepository* getRepository() const {
        return repository.get();
    }

    std::vector<std::shared_ptr<IPackageBase>> getAllPackages() const {
        return repository->getAllPackages();
    }

    std::vector<std::shared_ptr<IPackageBase>> getInstalledPackages() const {
        auto allPackages = repository->getAllPackages();
        std::vector<std::shared_ptr<IPackageBase>> installed;
        
        for (const auto& pkg : allPackages) {
            if (pkg->isInstalled()) {
                installed.push_back(pkg);
            }
        }
        
        return installed;
    }

    void cleanUnusedAuxiliaryPackages() {
        auto unusedPackages = repository->getUnusedPackages();
        for (const auto& pkg : unusedPackages) {
            if (pkg->isInstalled()) {
                pkg->setInstalled(false);
            }
        }
}
};

#endif // PACKAGEMANAGERSERVICE_H
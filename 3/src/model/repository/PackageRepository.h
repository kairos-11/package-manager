#ifndef PACKAGEREPOSITORY_H
#define PACKAGEREPOSITORY_H

#include "Table.h"
#include "../entities/interface/IPackageBase.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <functional>
#include <unordered_map>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>

class PackageRepository {
private:
    Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>> packages;

    bool hasCycleDFS(const std::string& packageName, size_t version,
                     std::unordered_map<std::string, bool>& visited,
                     std::unordered_map<std::string, bool>& recStack) const {
        std::string key = packageName + "_" + std::to_string(version);

        if (!visited[key]) {
            visited[key] = true;
            recStack[key] = true;

            std::shared_ptr<IPackageBase> package;
            try {
                package = getPackage(packageName, version);
            } catch (...) {
                package = nullptr;
            }

            if (package) {
                if (package->getType() == PackageType::MAIN || package->getType() == PackageType::AUXILIARY) {
                    if (auto concretePackage = std::dynamic_pointer_cast<Package>(package)) {
                        const auto& requiredNames = concretePackage->getRequiredPackageNames();

                        for (const auto& reqName : requiredNames) {
                            std::shared_ptr<IPackageBase> reqPackage;
                            try {
                                reqPackage = getLatestVersion(reqName);
                            } catch (...) {
                                reqPackage = nullptr;
                            }

                            if (reqPackage) {
                                std::string reqKey = reqName + "_" + std::to_string(reqPackage->getVersion());

                                if (!visited[reqKey] && hasCycleDFS(reqName, reqPackage->getVersion(), visited, recStack)) {
                                    return true;
                                } else if (recStack[reqKey]) {
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }

        recStack[key] = false;
        return false;
    }


public:
    PackageRepository() = default;
    ~PackageRepository() = default;

    void addPackage(std::shared_ptr<IPackageBase> package) {
        if (!package) return;
        
        std::pair<std::string, size_t> key = {package->getName(), package->getVersion()};
        
        auto allPackages = getAllPackages();
        for (auto& pkg : allPackages){
            if (pkg.get()->getType() == PackageType::EMPTY) continue;
            auto concrete = std::dynamic_pointer_cast<Package>(pkg);
            if (!concrete) continue;
            auto &req = concrete->getRequiredPackageNames();
            if (std::find(req.begin(), req.end(), package->getName()) != req.end()){
                concrete->resolveRequiredPackage(package->getName(), package);
            }
        }
        
        if (auto concretePackage = std::dynamic_pointer_cast<Package>(package)) {
            const auto& requiredNames = concretePackage->getRequiredPackageNames();
            for (const auto& reqName : requiredNames) {
                auto reqPackage = getLatestVersion(reqName);
                if (reqPackage) {
                    concretePackage->resolveRequiredPackage(reqName, reqPackage);
                }
            }
        }

        if (packages.find(key)) {
            packages[key] = package;
        } else {
            packages.insert(key, package);
            if (hasCycles()){
                packages.erase(key);
                throw std::runtime_error("Adding this package would create a cycle");
            }
        }


    }

    bool removePackage(const std::string& fileName, size_t version) {
        std::pair<std::string, size_t> key = {fileName, version};
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            auto pkg = it->second;
            if (auto concretePackage = std::dynamic_pointer_cast<Package>(pkg)) {
                const auto& requiredNames = concretePackage->getRequiredPackageNames();
                if (std::find(requiredNames.begin(), requiredNames.end(), fileName) != requiredNames.end()) {
                    return false;
                }
            }
        }
        
        return packages.erase(key);
    }

    bool removePackageByName(const std::string& fileName) {
        bool removedAny = false;
        auto allVersions = getAllVersions(fileName);
        
        for (const auto& pkg : allVersions) {
            if (removePackage(fileName, pkg->getVersion())) {
                removedAny = true;
            }
        }
        
        return removedAny;
    }

    std::shared_ptr<IPackageBase> getPackage(const std::string& fileName, size_t version) const {
        std::pair<std::string, size_t> key = {fileName, version};
        auto* found = packages.find(key);
        // if (found == nullptr) throw std::runtime_error("Package not found");

        return *found;
    }

    std::shared_ptr<IPackageBase> getLatestVersion(const std::string& fileName) const {
        std::shared_ptr<IPackageBase> latest = nullptr;
        size_t maxVersion = 0;
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& key = it->first;
            auto pkg = it->second;
            if (key.first == fileName && pkg->getVersion() > maxVersion) {
                maxVersion = pkg->getVersion();
                latest = pkg;
            }
        }
        // if (latest == nullptr) throw std::runtime_error("Package" + fileName + "not found");
        
        return latest;
    }

    std::vector<std::shared_ptr<IPackageBase>> getAllVersions(const std::string& fileName) const {
        std::vector<std::shared_ptr<IPackageBase>> result;
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& key = it->first;
            auto pkg = it->second;
            
            if (key.first == fileName) {
                result.push_back(pkg);
            }
        }
        
        std::sort(result.begin(), result.end(),
            [](const std::shared_ptr<IPackageBase>& a, const std::shared_ptr<IPackageBase>& b) {
                return a->getVersion() > b->getVersion();
            });

        if (result.empty()) throw std::runtime_error("Package not found");
        
        return result;
    }

    bool hasPackage(const std::string& fileName, size_t version) const {
        std::pair<std::string, size_t> key = {fileName, version};
        return packages.find(key) != nullptr;
    }

    bool hasPackage(const std::string& fileName) const {
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& key = it->first;
            if (key.first == fileName) {
                return true;
            }
        }
        return false;
    }

    std::vector<std::shared_ptr<IPackageBase>> getAllPackages() const {
        std::vector<std::shared_ptr<IPackageBase>> result;
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            result.push_back(it->second);
        }
        
        return result;
    }

    bool updatePackage(const std::string& fileName, size_t version, std::shared_ptr<IPackageBase> newPackage) {
        if (!newPackage) return false;
        
        std::pair<std::string, size_t> key = {fileName, version};
        
        if (!packages.find(key)) {
            return false;
        }
        
        if (newPackage->getName() != fileName) {
            return false;
        }
        
        packages[key] = newPackage;
        return true;
    }

    bool hasCycles() const {
        std::unordered_map<std::string, bool> visited;
        std::unordered_map<std::string, bool> recStack;
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& key = it->first;
            std::string mapKey = key.first + "_" + std::to_string(key.second);
            visited[mapKey] = false;
            recStack[mapKey] = false;
        }
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& key = it->first;
            std::string mapKey = key.first + "_" + std::to_string(key.second);
            
            if (!visited[mapKey]) {
                if (hasCycleDFS(key.first, key.second, visited, recStack)) {
                    return true;
                }
            }
        }
        
        return false;
    }

    std::vector<std::shared_ptr<IPackageBase>> getUnusedPackages() const {
        std::vector<std::shared_ptr<IPackageBase>> result;
        
        std::unordered_set<std::string> usedAuxiliaryPackages;
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& pkg = it->second;
            
            if (pkg->getType() == PackageType::MAIN) {
                if (auto concretePackage = std::dynamic_pointer_cast<Package>(pkg)) {
                    const auto& requiredNames = concretePackage->getRequiredPackageNames();
                    usedAuxiliaryPackages.insert(requiredNames.begin(), requiredNames.end());
                }
            }
        }
        
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& pkg = it->second;
            
            if (pkg->getType() == PackageType::AUXILIARY) {
                if (usedAuxiliaryPackages.find(pkg->getName()) == usedAuxiliaryPackages.end()) {
                    result.push_back(pkg);
                }
            }
        }
        
        return result;
    }

    size_t size() const {
        return packages.size();
    }

    using iterator = Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>>::iterator;
    using const_iterator = Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>>::const_iterator;

    iterator begin() {
        return packages.begin();
    }

    iterator end() {
        return packages.end();
    }

    const_iterator begin() const {
        return packages.begin();
    }

    const_iterator end() const {
        return packages.end();
    }
};

#endif // PACKAGEREPOSITORY_H
#pragma once

#include "interface/IPackageBase.h"
#include <string>
#include <stdexcept>
#include <memory>
#include <vector>
#include <algorithm>

class Package : public IPackageBase{
private:
    PackageType type;

    std::string name;
    std::string publisher;
    size_t lastVersion;
    size_t currentVersion;
    std::vector<std::string> requiredPackageNames;

    bool installed;

    std::vector<std::shared_ptr<IPackageBase>> requiredPackageObjects;

public:
    Package() : type(PackageType::MAIN), lastVersion(0), currentVersion(0), installed(false) {};
    Package(PackageType type, std::string name, std::string publisher, size_t lastVersion, size_t currentVersion, std::vector<std::string> names, std::vector<std::shared_ptr<IPackageBase>> objects, bool installed)
        : type(type), name(name), publisher(publisher), lastVersion(lastVersion), installed(installed),
          currentVersion(currentVersion), requiredPackageNames(names), requiredPackageObjects(objects) {};
    Package(std::string name, std::string publisher, size_t last, size_t current)
        : name(name), publisher(publisher), lastVersion(last), currentVersion(current), installed(false)
        {};

    PackageType getType() const override {
        return type;
    }

    std::string getName() const override {
        return name;
    }

    size_t getVersion() const override {
        return currentVersion;
    }

    bool isInstalled() const override {
        return installed;
    }

    void setInstalled(bool new_installed) override {
        installed = new_installed;
    }

    void input(std::istream& is, std::ostream& os) override {
        os << "Enter package type (0-MAIN, 1-AUXILIARY): ";
        int typeInput;
        is >> typeInput;
        type = static_cast<PackageType>(typeInput);
        
        os << "Enter package name: ";
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, name);
        
        os << "Enter publisher: ";
        std::getline(is, publisher);
        
        os << "Enter current version: ";
        is >> currentVersion;
        
        os << "Enter last available version: ";
        is >> lastVersion;
        
        os << "Is installed? (0-No, 1-Yes): ";
        int installedInput;
        is >> installedInput;
        installed = (installedInput == 1);
        
        requiredPackageNames.clear();
        requiredPackageObjects.clear();
        
        os << "Enter number of required packages: ";
        size_t num;
        is >> num;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        for (size_t i = 0; i < num; ++i) {
            os << "Enter name of required package #" << (i + 1) << ": ";
            std::string requiredName;
            std::getline(is, requiredName);
            requiredPackageNames.push_back(requiredName);
        }
    }

    void output(std::ostream& os) override {
        os << "Package Type: " 
           << (type == PackageType::MAIN ? "MAIN" : 
               type == PackageType::AUXILIARY ? "AUXILIARY" : "UNKNOWN")
           << std::endl;
        os << "Name: " << name << std::endl;
        os << "Publisher: " << publisher << std::endl;
        os << "Current Version: " << currentVersion << std::endl;
        os << "Last Version: " << lastVersion << std::endl;
        os << "Installed: " << (installed ? "Yes" : "No") << std::endl;
        
        os << "Required Packages (" << requiredPackageNames.size() << "):" << std::endl;
        for (size_t i = 0; i < requiredPackageNames.size(); ++i) {
            os << "  " << (i + 1) << ". " << requiredPackageNames[i];
            if (i < requiredPackageObjects.size() && requiredPackageObjects[i]) {
                os << " [Object available]";
            }
            os << std::endl;
        }
    }

    void load_file(std::istream& is) override {
        auto read_non_empty = [&](std::string &out)->bool {
            while (std::getline(is, out)) {
                if (!out.empty()) return true;
            }
            return false;
        };

        std::string line;
        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading package name");
        name = line;

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading publisher");
        publisher = line;

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading currentVersion");
        currentVersion = static_cast<size_t>(std::stoull(line));

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading lastVersion");
        lastVersion = static_cast<size_t>(std::stoull(line));

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading installed flag");
        installed = (line == "1");

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading numRequirements");
        size_t numRequirements = static_cast<size_t>(std::stoull(line));

        requiredPackageNames.clear();
        requiredPackageObjects.clear();
        for (size_t i = 0; i < numRequirements; ++i) {
            if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading dependency name");
            requiredPackageNames.push_back(line);
        }

    }

    void export_file(std::ostream& os) override {
        os << static_cast<int>(type) << std::endl;
        os << name << std::endl;
        os << publisher << std::endl;
        os << currentVersion << std::endl;
        os << lastVersion << std::endl;
        os << (installed ? 1 : 0) << std::endl;
        os << requiredPackageNames.size() << std::endl;
        for (const auto& req : requiredPackageNames) {
            os << req << std::endl;
        }
    }


    bool isUpdateAvailable() const {
        return lastVersion > currentVersion;
    }
    
    size_t getUpdateDifference() const {
        return lastVersion > currentVersion ? lastVersion - currentVersion : 0;
    }
    
    
    void addRequiredPackage(const std::string& packageName, std::shared_ptr<IPackageBase> packageObj = nullptr) {
        requiredPackageNames.push_back(packageName);
        requiredPackageObjects.push_back(packageObj);
    }
    
    bool removeRequiredPackage(const std::string& packageName) {
        auto it = std::find(requiredPackageNames.begin(), requiredPackageNames.end(), packageName);
        if (it != requiredPackageNames.end()) {
            size_t index = std::distance(requiredPackageNames.begin(), it);
            requiredPackageNames.erase(it);
            
            if (index < requiredPackageObjects.size()) {
                requiredPackageObjects.erase(requiredPackageObjects.begin() + index);
            }
            return true;
        }
        return false;
    }
    
    bool areAllRequirementsResolved() const {
        return std::all_of(requiredPackageObjects.begin(), requiredPackageObjects.end(),
                          [](const std::shared_ptr<IPackageBase>& pkg) { return pkg != nullptr; });
    }
    
    bool resolveRequiredPackage(const std::string& packageName, std::shared_ptr<IPackageBase> packageObj) {
        for (size_t i = 0; i < requiredPackageNames.size(); ++i) {
            if (requiredPackageNames[i] == packageName) {
                if (i < requiredPackageObjects.size()) {
                    requiredPackageObjects[i] = packageObj;
                } else {
                    requiredPackageObjects.push_back(packageObj);
                }
                return true;
            }
        }
        return false;
    }
    
    std::string getPublisher() const { return publisher; }
    size_t getLastVersion() const { return lastVersion; }
    size_t getCurrentVersion() const { return currentVersion; }
    const std::vector<std::string>& getRequiredPackageNames() const { return requiredPackageNames; }
    const std::vector<std::shared_ptr<IPackageBase>>& getRequiredPackageObjects() const { return requiredPackageObjects; }
    
    void setName(const std::string& newName) { name = newName; }
    void setPublisher(const std::string& newPublisher) { publisher = newPublisher; }
    void setLastVersion(size_t version) { lastVersion = version; }
    void setCurrentVersion(size_t version) { currentVersion = version; }
    void setType(PackageType newType) { type = newType; }
};


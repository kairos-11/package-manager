#ifndef IPACKAGEINSTALLABLE_H
#define IPACKAGEINSTALLABLE_H

#include <string>

class IPackageInstallable {
public:
    virtual ~IPackageInstallable() = default;

    // Getters
    virtual std::string getFileName() const = 0;
    virtual std::string getPublisher() const = 0;
    virtual size_t getLastVersion() const = 0;
    virtual size_t getInstalledVersion() const = 0;

    // Setters
    virtual void setFileName(const std::string& fileName) = 0;
    virtual void setPublisher(const std::string& publisher) = 0;
    virtual void setLastVersion(size_t version) = 0;
    virtual void setInstalledVersion(size_t version) = 0;
};

#endif // IPACKAGEINSTALLABLE_H
#ifndef DEFAULTPACKAGEINSTALLABLE_H
#define DEFAULTPACKAGEINSTALLABLE_H

#include "../interfaces/IPackageInstallable.h"
#include <string>

class DefaultPackageInstallable : public IPackageInstallable {
protected:
    std::string fileName;
    std::string publisher;
    size_t lastVersion;
    size_t installedVersion;

public:
    DefaultPackageInstallable();
    DefaultPackageInstallable(const std::string& fileName, const std::string& publisher);
    virtual ~DefaultPackageInstallable() = default;

    // IPackageInstallable methods
    std::string getFileName() const override;
    std::string getPublisher() const override;
    size_t getLastVersion() const override;
    size_t getInstalledVersion() const override;

    void setFileNamaree(const std::string& fileName) override;  
    void setPublisher(const std::string& publisher) override;
    void setLastVersion(size_t version) override;
    void setInstalledVersion(size_t version) override;
};

#endif // DEFAULTPACKAGEINSTALLABLE_H
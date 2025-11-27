#ifndef MAINPACKAGE_H
#define MAINPACKAGE_H

#include "default/DefaultPackageBase.h"
#include "default/DefaultPackageInstallable.h"
#include "default/DefaultPackageWithDependencies.h"
#include <string>
#include <vector>
#include <memory>

class MainPackage : public DefaultPackageBase, public DefaultPackageInstallable, public DefaultPackageWithDependencies {
public:
    MainPackage();
    MainPackage(const std::string& fileName,
                const std::string& publisher);
};

#endif // MAINPACKAGE_H
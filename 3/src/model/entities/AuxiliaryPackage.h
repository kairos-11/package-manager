#ifndef AUXILIARYPACKAGE_H
#define AUXILIARYPACKAGE_H

#include "default/DefaultPackageBase.h"
#include "default/DefaultPackageInstallable.h"
#include "default/DefaultPackageWithDependencies.h"
#include <string>
#include <vector>
#include <memory>

class AuxiliaryPackage : public DefaultPackageBase, public DefaultPackageInstallable, public DefaultPackageWithDependencies {
public:
    AuxiliaryPackage();
    AuxiliaryPackage(const std::string& fileName,
                     const std::string& publisher);
};

#endif // AUXILIARYPACKAGE_H
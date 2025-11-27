#ifndef EMPTYPACKAGE_H
#define EMPTYPACKAGE_H

#include "default/DefaultPackageBase.h"
#include "default/DefaultEmptyPackage.h"

class EmptyPackage : public DefaultPackageBase, public DefaultEmptyPackage {
public:
    EmptyPackage();
    EmptyPackage(std::shared_ptr<IPackageBase> linkedPackage);
};

#endif // EMPTYPACKAGE_H
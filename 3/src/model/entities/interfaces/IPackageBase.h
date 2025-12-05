#ifndef IPACKAGEBASE_H
#define IPACKAGEBASE_H

#include <string>
#include <memory>

enum class PackageType {
    MAIN,           // Пакет с основной функциональностью
    AUXILIARY,      // Пакет со вспомогательным ПО (библиотеки)
    EMPTY           // "Пустой" пакет
};

class IPackageBase {
public:
    virtual ~IPackageBase() = default;

    virtual PackageType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual size_t getVersion() const = 0;
    virtual bool isInstalled() const = 0;

    virtual void setType(PackageType type) = 0;
    virtual void setInstalled(bool installed) = 0;
    

};

#endif // IPACKAGEBASE_H
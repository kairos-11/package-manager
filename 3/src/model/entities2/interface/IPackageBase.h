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
protected:
    IPackageBase() = default;
public:
    virtual ~IPackageBase() = default;

    virtual PackageType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual size_t getVersion() const = 0;
    virtual bool isInstalled() const = 0;

    virtual void setInstalled(bool installed) = 0;
    
    virtual ~IPackageBase() = default;

    virtual void input(std::istream& is, std::ostream& os) = 0;
    virtual void output(std::ostream& os) = 0;

    virtual void load_file(std::istream& is) = 0;
    virtual void export_file(std::ostream& os) = 0;

};

#endif // IPACKAGEBASE_H
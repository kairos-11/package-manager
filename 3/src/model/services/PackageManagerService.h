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



/**
 * @class PackageManagerService
 * @brief Сервисный слой для управления пакетами с бизнес-логикой
 * 
 * Класс предоставляет высокоуровневые операции для работы с пакетами:
 * установка, удаление, обновление, разделение и объединение пакетов,
 * а также загрузка/сохранение состояния из/в файл.
 * 
 * @note Реализует автоматическое разрешение зависимостей между пакетами
 * @note Проверяет корректность операций (отсутствие циклических зависимостей,
 *          существование зависимых пакетов и т.д.)
 */
class PackageManagerService {
private:
    std::unique_ptr<PackageRepository> repository; /**< Репозиторий для хранения пакетов */


    /**
     * @brief Вспомогательный метод для рекурсивной установки пакета
     * 
     * Рекурсивно устанавливает пакет и все его зависимости.
     * 
     * @param package Указатель на устанавливаемый пакет
     * @param installed Множество уже установленных пакетов (для предотвращения повторной установки)
     * @return true если установка успешна, false в противном случае
     * 
     * @throws std::runtime_error Если зависимый пакет не существует или связанный пакет для EMPTY не найден
     */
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
    
    /**
     * @brief Вспомогательный метод для рекурсивного удаления пакета
     * 
     * Рекурсивно удаляет пакет и, опционально, неиспользуемые зависимости.
     * 
     * @param packageName Имя удаляемого пакета
     * @param version Версия удаляемого пакета
     * @param uninstalled Множество уже удаленных пакетов
     * @param removeAuxiliary Флаг удаления вспомогательных зависимостей
     * @return true если удаление успешно, false в противном случае
     */
    bool uninstallPackageHelper(const std::string& packageName, size_t version, 
                               std::unordered_set<std::string>& uninstalled, bool removeAuxiliary, const std::string& prev = "", size_t prev_version = 0) {
        
        std::string packageKey = packageName + "_" + std::to_string(version);
        
        if (uninstalled.find(packageKey) != uninstalled.end()) {
            return true;
        }

        if (isPackageReferenced(packageName, version, prev, prev_version)){
            throw std::runtime_error("Package " + packageName + " is referenced by others. ");
        }
        
        auto package = repository->getPackage(packageName, version);
        if (!package) {
            throw std::runtime_error("Package " + packageName + " not found ");
        }
        
        
        uninstalled.insert(packageKey);
        
        if (package->getType() == PackageType::AUXILIARY && !removeAuxiliary) {
            return true;
        }
         
        if (package->getType() != PackageType::EMPTY && removeAuxiliary) {
            if (auto concretePkg = std::dynamic_pointer_cast<Package>(package)) {
                const auto& requiredObjects = concretePkg->getRequiredPackageObjects();
                for (const auto& dep : requiredObjects) {
                    if (dep && dep->isInstalled()) {
                        if (!isPackageReferenced(dep->getName(), dep->getVersion(), packageName, version)) {
                            uninstallPackageHelper(dep->getName(), dep->getVersion(), uninstalled, removeAuxiliary, packageName, version);
                        }
                    }
                }
            }
        }
        package->setInstalled(false);
        
        return true;
    }

    /**
     * @brief Собрать все зависимости пакета
     * 
     * Рекурсивно собирает имена всех зависимых пакетов.
     * 
     * @param package Пакет, зависимости которого собираются
     * @param dependencies Множество для сбора имен зависимостей
     */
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


    /**
     * @brief Проверить, используется ли пакет другими установленными пакетами
     * 
     * @param packageName Имя проверяемого пакета
     * @param version Версия проверяемого пакета
     * @param ignorePackage Имя пакета, который следует игнорировать (например, удаляемого)
     * @param ignoreVersion Версия игнорируемого пакета
     * @return true если пакет используется, false в противном случае
     */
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
    /**
     * @brief Конструктор по умолчанию
     * 
     * Создает сервис с новым репозиторием.
     */
    PackageManagerService() : repository(std::make_unique<PackageRepository>()) {}

    /**
     * @brief Деструктор по умолчанию
     */
    ~PackageManagerService() = default;


    /**
     * @brief Инициализировать систему заданными пакетами
     * 
     * Устанавливает все пакеты из списка, вызывая installPackage для каждого.
     * 
     * @param requiredPackages Вектор имен пакетов для установки
     */
    void initializeWithPackages(const std::vector<std::string>& requiredPackages) {
        for (const auto& packageName : requiredPackages) {
            installPackage(packageName);
        }
    }
    
    /**
     * @brief Установить конкретную версию пакета
     * 
     * Устанавливает указанную версию пакета и все его зависимости.
     * 
     * @param packageName Имя устанавливаемого пакета
     * @param version Версия устанавливаемого пакета
     * @return true если установка успешна, false если пакет не найден
     * 
     * @throws std::runtime_error Если зависимый пакет не существует
     */
    bool installPackage(const std::string& packageName, size_t version) {
        auto package = repository->getPackage(packageName, version);
        if (!package) return false;
        
        std::unordered_set<std::string> installed;
        return installPackageHelper(package, installed);
    }

    /**
     * @brief Установить последнюю версию пакета
     * 
     * Устанавливает последнюю доступную версию пакета.
     * 
     * @param packageName Имя устанавливаемого пакета
     * @return true если установка успешна, false если пакет не найден
     */
    bool installPackage(const std::string& packageName) {
        auto latestVersion = repository->getLatestVersion(packageName);
        if (!latestVersion) return false;
        
        return installPackage(packageName, latestVersion->getVersion());
    }

    /**
     * @brief Удалить конкретную версию пакета
     * 
     * Удаляет указанную версию пакета. При удалении MAIN пакета может
     * также удалить неиспользуемые вспомогательные зависимости.
     * 
     * @param packageName Имя удаляемого пакета
     * @param version Версия удаляемого пакета
     * @param removeAuxiliary Флаг удаления неиспользуемых вспомогательных зависимостей
     * @return true если удаление успешно, false если пакет не найден
     */
    bool uninstallPackage(const std::string& packageName, size_t version, bool removeAuxiliary = true) {
        std::unordered_set<std::string> uninstalled;
        return uninstallPackageHelper(packageName, version, uninstalled, removeAuxiliary);
    }

    /**
     * @brief Удалить последнюю версию пакета
     * 
     * Удаляет последнюю доступную версию пакета.
     * 
     * @param packageName Имя удаляемого пакета
     * @param removeAuxiliary Флаг удаления неиспользуемых вспомогательных зависимостей
     * @return true если удаление успешно, false если пакет не найден
     */
    bool uninstallPackage(const std::string& packageName, bool removeAuxiliary = true) {
        auto package = repository->getLatestVersion(packageName);
        if (!package) return false;
        
        return uninstallPackage(packageName, package->getVersion(), removeAuxiliary);
    }

    
    /**
     * @brief Обновить все установленные пакеты
     * 
     * Для каждого установленного пакета, имеющего доступные обновления,
     * устанавливает последнюю версию.
     * 
     * @return std::vector<std::string> Вектор строк с информацией об обновленных пакетах
     * 
     * @note Формат строки: "имя updated from vстарая_версия to vновая_версия"
     */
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
                        repository->updateKey(
                            concretePkg->getName(),
                            std::stoul(oldVersion),
                            std::stoul(newVersion)
                        );
                        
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

    /**
     * @brief Обновить конкретную версию пакета до последней
     * 
     * Обновляет версию пакета, если доступно обновление.
     * 
     * @param packageName Имя обновляемого пакета
     * @param version Текущая версия пакета
     * @return true если обновление выполнено, false если пакет не найден или обновление недоступно
     */
    bool updatePackage(const std::string& packageName, size_t version) {
        auto package = repository->getPackage(packageName, version);
        if (!package) return false;

        if (auto concrete = std::dynamic_pointer_cast<Package>(package)) {
            if (!concrete->isUpdateAvailable()) return false;

            size_t oldVersion = concrete->getCurrentVersion();
            size_t newVersion = concrete->getLastVersion();

            concrete->setCurrentVersion(newVersion);

            repository->updateKey(packageName, oldVersion, newVersion);

            return true;
        }
        return false;
    }


    /**
     * @brief Добавить пакет в систему
     * 
     * Добавляет пакет в репозиторий, автоматически разрешая зависимости.
     * Для EMPTY пакетов пытается найти связанный пакет.
     * 
     * @param package Указатель на добавляемый пакет
     * @return true если пакет успешно добавлен, false если передан nullptr
     * 
     * @note Для EMPTY пакетов, если связанный пакет не найден, устанавливается nullptr
     */
    bool addPackage(std::shared_ptr<IPackageBase> package) {
        if (!package) return false;

        if (package->getType() == PackageType::EMPTY) {
            auto emptyPkg = std::dynamic_pointer_cast<EmptyPackage>(package);

            if (!emptyPkg->getLinkedPackage()) {
                auto linked = repository->getLatestVersion(emptyPkg->getLinkedPackageName());
                if (linked) {
                    emptyPkg->setLinkedPackage(linked);
                } else {
                    emptyPkg->setLinkedPackage(nullptr);
                }
            }
        }

        repository->addPackage(package);
        return true;
    }

    /**
     * @brief Получить информацию о конкретной версии пакета
     * 
     * @param packageName Имя пакета
     * @param version Версия пакета
     * @return std::shared_ptr<IPackageBase> Указатель на пакет или nullptr, если не найден
     */
    std::shared_ptr<IPackageBase> getPackageInfo(const std::string& packageName, size_t version) const {
        return repository->getPackage(packageName, version);
    }

    /**
     * @brief Получить информацию о последней версии пакета
     * 
     * @param packageName Имя пакета
     * @return std::shared_ptr<IPackageBase> Указатель на последнюю версию пакета или nullptr
     */
    std::shared_ptr<IPackageBase> getPackageInfo(const std::string& packageName) const {
        return repository->getLatestVersion(packageName);
    }

    /**
     * @brief Удалить конкретную версию пакета из репозитория
     * 
     * Удаляет пакет, если он не установлен и не требуется другим пакетам.
     * 
     * @param packageName Имя удаляемого пакета
     * @param version Версия удаляемого пакета
     * @return true если пакет удален, false в противном случае
     * 
     * @throws std::runtime_error Если пакет установлен или требуется другим пакетом
     */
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

    /**
     * @brief Удалить последнюю версию пакета из репозитория
     * 
     * @param packageName Имя удаляемого пакета
     * @return true если пакет удален, false если пакет не найден
     */
    bool removePackage(const std::string& packageName) {
        auto latest = repository->getLatestVersion(packageName);
        if (!latest) return false;
        
        return removePackage(packageName, latest->getVersion());
    }
    


    /**
     * @brief Обновить последнюю версию пакета
     * 
     * @param packageName Имя обновляемого пакета
     * @return true если обновление выполнено, false если пакет не найден или обновление недоступно
     */
    bool updatePackage(const std::string& packageName) {
        auto latest = repository->getLatestVersion(packageName);
        if (!latest) return false;
        
        return updatePackage(packageName, latest->getVersion());
    }

    /**
     * @brief Разделить вспомогательный пакет на несколько частей
     * 
     * Создает указанное количество новых пакетов с теми же характеристиками,
     * что и исходный пакет, но с разными именами.
     * 
     * @param packageName Имя разделяемого пакета
     * @param partsCount Количество частей (должно быть больше 1)
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор созданных пакетов
     * 
     * @throws std::invalid_argument Если partsCount <= 1
     * @throws std::runtime_error Если пакет не найден или не является AUXILIARY
     */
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

    /**
     * @brief Объединить несколько пакетов в один
     * 
     * Создает новый пакет, объединяющий характеристики нескольких пакетов.
     * 
     * @param packageNames Вектор имен объединяемых пакетов
     * @param newName Имя нового пакета
     * @return std::shared_ptr<IPackageBase> Указатель на созданный пакет или nullptr при ошибке
     * 
     * @throws std::invalid_argument Если список пакетов пуст
     * @throws std::runtime_error Если какой-либо пакет не найден, является EMPTY или пакеты разных типов
     */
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

    /**
     * @brief Загрузить состояние системы из файла
     * 
     * Читает пакеты из файла и добавляет их в репозиторий.
     * Формат файла должен соответствовать формату, создаваемому saveToFile().
     * 
     * @param filename Имя файла для загрузки
     * @return true если загрузка успешна
     * 
     * @throws std::runtime_error Если файл не может быть открыт или имеет некорректный формат
     */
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
                            emptyPkg->setLinkedPackage(linked);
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

    /**
     * @brief Сохранить состояние системы в файл
     * 
     * Сохраняет все пакеты из репозитория в файл.
     * 
     * @param filename Имя файла для сохранения
     * @return true если сохранение успешно
     * 
     * @throws std::runtime_error Если файл не может быть создан или произошла ошибка записи
     */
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

    
    /**
     * @brief Получить указатель на репозиторий
     * 
     * @return PackageRepository* Указатель на внутренний репозиторий
     */
    PackageRepository* getRepository() const {
        return repository.get();
    }

    /**
     * @brief Получить все пакеты в системе
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор всех пакетов
     */
    std::vector<std::shared_ptr<IPackageBase>> getAllPackages() const {
        return repository->getAllPackages();
    }

    /**
     * @brief Получить все установленные пакеты
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор установленных пакетов
     */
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

    /**
     * @brief Очистить неиспользуемые вспомогательные пакеты
     * 
     * Помечает как не установленные все вспомогательные пакеты,
     * которые не используются ни одним установленным MAIN пакетом.
     */
    void cleanUnusedAuxiliaryPackages() {
        auto unusedPackages = repository->getUnusedPackages();
        for (const auto& pkg : unusedPackages) {
            if (pkg->isInstalled()) {
                pkg->setInstalled(false);
            }
        }
    }

    /**
     * @brief Очистить неиспользуемые вспомогательные пакеты многопоточно
     * 
     * Помечает как не установленные все вспомогательные пакеты,
     * которые не используются ни одним установленным MAIN пакетом.
     */
    void cleanUnusedAuxiliaryPackagesParallel(size_t threadCount = std::thread::hardware_concurrency()) {
        auto unused = repository->getUnusedPackagesParallel(threadCount);

        for (const auto& pkg : unused) {
            if (pkg->isInstalled()) {
                pkg->setInstalled(false);
            }
        }
}
};

#endif // PACKAGEMANAGERSERVICE_H
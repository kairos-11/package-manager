#ifndef PACKAGEREPOSITORY_H
#define PACKAGEREPOSITORY_H

#include "Table.h"
#include "../entities/interface/IPackageBase.h"
#include "../entities/Package.h"
#include "../entities/EmptyPackage.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <functional>
#include <unordered_map>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>
#include <iostream>
#include <thread>
#include <mutex>


/**
 * @class PackageRepository
 * @brief Репозиторий для хранения и управления пакетами в системе
 * 
 * Класс представляет собой хранилище пакетов всех типов (MAIN, AUXILIARY, EMPTY).
 * Использует хеш-таблицу для быстрого доступа к пакетам по имени и версии.
 * Предоставляет методы для добавления, удаления, поиска и проверки зависимостей пакетов.
 * 
 * @note Автоматически разрешает зависимости между пакетами при добавлении
 * @warning Проверяет наличие циклических зависимостей при добавлении новых пакетов
 */
class PackageRepository {
private:
    Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>> packages; /**< Таблица, с перемешиванием сцеплением, ключ <Название, Версия> значение - указатель на пакет */


    /**
     * @brief Вспомогательная функция для обнаружения циклов в графе зависимостей
     * 
     * Использует алгоритм DFS для поиска циклов в графе зависимостей пакетов.
     * 
     * @param packageName Имя пакета для проверки
     * @param version Версия пакета
     * @param visited Карта посещенных узлов (пакетов)
     * @param recStack Карта узлов в текущем стеке рекурсии
     * @return true если обнаружен цикл, false в противном случае
     */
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

    /**
     * @brief Конструктор по умолчанию
     */
    PackageRepository() = default;

    /**
     * @brief Деструктор по умолчанию
     */
    ~PackageRepository() = default;

    /**
     * @brief Добавить пакет в репозиторий
     * 
     * Добавляет пакет в репозиторий, разрешая его зависимости и проверяя
     * отсутствие циклических зависимостей. Для EMPTY пакетов пытается найти
     * связанный пакет.
     * 
     * @param package Указатель на добавляемый пакет
     * 
     * @throws std::runtime_error Если добавление пакета создает циклическую зависимость
     * 
     * @note Если пакет с таким же именем и версией уже существует, он будет заменен
     * @note Для MAIN и AUXILIARY пакетов автоматически разрешаются зависимости
     * @note Для EMPTY пакетов автоматически устанавливается ссылка на связанный пакет
     */
    void addPackage(std::shared_ptr<IPackageBase> package, bool checkCycles = true) {
        if (!package) return;

        std::pair<std::string, size_t> key = {package->getName(), package->getVersion()};

        if (package->getType() == PackageType::EMPTY) {
            auto empty = std::dynamic_pointer_cast<EmptyPackage>(package);
            std::string linked = empty->getLinkedPackageName();

            auto real = getLatestVersion(linked);
            if (real) empty->setLinkedPackage(real);
        }
        


        // auto allPackages = getAllPackages();
        // for (auto& pkg : allPackages) {
        //     if (pkg->getType() == PackageType::EMPTY) continue;
        //     auto concrete = std::dynamic_pointer_cast<Package>(pkg);
        //     if (!concrete) continue;
        //     const auto &req = concrete->getRequiredPackageNames();
        //     if (std::find(req.begin(), req.end(), package->getName()) != req.end()) {
        //         concrete->resolveRequiredPackage(package->getName(), package);
        //     }
        // }

        if (auto concrete = std::dynamic_pointer_cast<Package>(package)) {
            for (const auto& depName : concrete->getRequiredPackageNames()) {
                auto dep = getLatestVersion(depName);
                if (dep)
                    concrete->resolveRequiredPackage(depName, dep);
            }
        }


        auto cleanupReferencesTo = [&](const std::string& removedName) {
            for (auto it = packages.begin(); it != packages.end(); ++it) {
                auto &pkg = it->second;
                if (pkg->getType() == PackageType::EMPTY) continue;
                if (auto concrete = std::dynamic_pointer_cast<Package>(pkg)) {
                    const auto &names = concrete->getRequiredPackageNames();
                    const auto &objs = concrete->getRequiredPackageObjects();
                    for (size_t i = 0; i < names.size(); ++i) {
                        if (names[i] == removedName) {
                            if (i < objs.size()) {
                                concrete->resolveRequiredPackage(removedName, nullptr);
                            }
                        }
                    }
                }
            }
        };

        if (packages.find(key)) {
            packages[key] = package;
        } else {
            packages.insert(key, package);

            if (checkCycles && hasCycles()) {
                packages.erase(key);

                cleanupReferencesTo(package->getName());

                throw std::runtime_error("Adding this package would create a cycle");
            }
        }
    }

    /**
     * @brief Удалить пакет по имени и версии
     * 
     * Удаляет конкретную версию пакета из репозитория, если она не требуется
     * другими пакетами.
     * 
     * @param fileName Имя удаляемого пакета
     * @param version Версия удаляемого пакета
     * @return true если пакет был найден и удален, false в противном случае
     * 
     * @note Пакет не может быть удален, если он требуется другим пакетам
     */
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

    /**
     * @brief Удалить все версии пакета по имени
     * 
     * Удаляет все версии пакета с указанным именем.
     * 
     * @param fileName Имя удаляемого пакета
     * @return true если была удалена хотя бы одна версия, false если пакет не найден
     */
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

    /**
     * @brief Получить пакет по имени и версии
     * 
     * Возвращает указатель на пакет с указанными именем и версией.
     * 
     * @param fileName Имя пакета
     * @param version Версия пакета
     * @return std::shared_ptr<IPackageBase> Указатель на пакет или nullptr, если не найден
     */
    std::shared_ptr<IPackageBase> getPackage(const std::string& fileName, size_t version) const {
        std::pair<std::string, size_t> key = {fileName, version};
        auto* found = packages.find(key);
        if (found == nullptr) return nullptr;
        return *found;
    }

    /**
     * @brief Получить последнюю версию пакета
     * 
     * Возвращает пакет с указанным именем, имеющий максимальную версию.
     * 
     * @param fileName Имя пакета
     * @return std::shared_ptr<IPackageBase> Указатель на последнюю версию пакета или nullptr
     * 
     * @note Если существует несколько пакетов с одинаковой максимальной версией,
     *       поведение не определено (вернется один из них)
     */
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
        return latest;
    }

    /**
     * @brief Получить все версии пакета
     * 
     * Возвращает все версии пакета с указанным именем, отсортированные по убыванию версии.
     * 
     * @param fileName Имя пакета
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор всех версий пакета
     * 
     * @throws std::runtime_error Если пакет с указанным именем не найден
     */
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

    /**
     * @brief Проверить наличие конкретной версии пакета
     * 
     * @param fileName Имя пакета
     * @param version Версия пакета
     * @return true если пакет с указанными именем и версией существует, false в противном случае
     */
    bool hasPackage(const std::string& fileName, size_t version) const {
        std::pair<std::string, size_t> key = {fileName, version};
        return packages.find(key) != nullptr;
    }

    /**
     * @brief Проверить наличие пакета (любой версии)
     * 
     * @param fileName Имя пакета
     * @return true если существует хотя бы одна версия пакета, false в противном случае
     */
    bool hasPackage(const std::string& fileName) const {
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& key = it->first;
            if (key.first == fileName) {
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Получить все пакеты в репозитории
     * 
     * Возвращает все пакеты, хранящиеся в репозитории, в произвольном порядке.
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор всех пакетов
     */
    std::vector<std::shared_ptr<IPackageBase>> getAllPackages() const {
        std::vector<std::shared_ptr<IPackageBase>> result;
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            result.push_back(it->second);
        }
        return result;
    }

    /**
     * @brief Обновить конкретную версию пакета
     * 
     * Заменяет существующий пакет новым объектом с теми же именем и версией.
     * 
     * @param fileName Имя обновляемого пакета
     * @param version Версия обновляемого пакета
     * @param newPackage Новый объект пакета
     * @return true если пакет был найден и обновлен, false в противном случае
     * 
     * @note Имя в newPackage должно совпадать с fileName
     */
    bool updatePackage(const std::string& fileName, size_t version, std::shared_ptr<IPackageBase> newPackage) {
        if (!newPackage) return false;

        std::pair<std::string, size_t> key = {fileName, version};
        if (!packages.find(key)) return false;

        if (newPackage->getName() != fileName) {
            return false;
        }

        packages[key] = newPackage;
        return true;
    }

    /**
     * @brief Проверить наличие циклических зависимостей
     * 
     * Проверяет весь граф зависимостей пакетов в репозитории на наличие циклов.
     * 
     * @return true если обнаружена циклическая зависимость, false в противном случае
     * 
     * @note Использует алгоритм DFS для обнаружения циклов
     */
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

    /**
     * @brief Получить неиспользуемые вспомогательные пакеты
     * 
     * Возвращает все AUXILIARY пакеты, которые не требуются ни одному MAIN пакету.
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор неиспользуемых вспомогательных пакетов
     * 
     * @note EMPTY пакеты не включаются в результат
     */
    std::vector<std::shared_ptr<IPackageBase>> getUnusedPackages() const {
        std::vector<std::shared_ptr<IPackageBase>> result;
        std::unordered_set<std::string> usedAuxiliaryPackages;
        for (auto it = packages.begin(); it != packages.end(); ++it) {
            const auto& pkg = it->second;
            if (pkg->getType() != PackageType::EMPTY) {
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

    /**
     * @brief Получить неиспользуемые вспомогательные пакеты многопоточно
     * 
     * Возвращает все AUXILIARY пакеты, которые не требуются ни одному MAIN пакету.
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор неиспользуемых вспомогательных пакетов
     * 
     * @note EMPTY пакеты не включаются в результат
     */
    std::vector<std::shared_ptr<IPackageBase>> getUnusedPackagesParallel(size_t threadCount = std::thread::hardware_concurrency()) const {
        auto allPackages = getAllPackages();
        if (allPackages.empty()) return {};
        
        if (threadCount < 1) threadCount = 1;
        std::vector<std::unordered_set<std::string>> local_used(threadCount);
        
        std::vector<std::thread> threads;
        size_t chunk_size = (allPackages.size() + threadCount - 1) / threadCount;
        
        for (size_t t = 0; t < threadCount; ++t) {
            size_t begin = t * chunk_size;
            size_t end = std::min(begin + chunk_size, allPackages.size());
            if (begin >= end) continue;
            
            threads.emplace_back([&, t, begin, end] {
                auto& local = local_used[t];
                for (size_t i = begin; i < end; ++i) {
                    const auto& pkg = allPackages[i];
                    if (pkg->getType() != PackageType::EMPTY) {
                        if (auto concrete = std::dynamic_pointer_cast<Package>(pkg)) {
                            const auto& req = concrete->getRequiredPackageNames();
                            local.insert(req.begin(), req.end());
                        }
                    }
                }
            });
        }
        
        for (auto& th : threads) th.join();
        
        std::unordered_set<std::string> usedAux;
        for (auto& local : local_used) {
            usedAux.insert(std::make_move_iterator(local.begin()), std::make_move_iterator(local.end()));
            local.clear();
        }
        
        std::vector<std::vector<std::shared_ptr<IPackageBase>>> local_results(threadCount);
        threads.clear();
        
        for (size_t t = 0; t < threadCount; ++t) {
            size_t begin = t * chunk_size;
            size_t end = std::min(begin + chunk_size, allPackages.size());
            if (begin >= end) continue;
            
            threads.emplace_back([&, t, begin, end] {
                auto& local_res = local_results[t];
                for (size_t i = begin; i < end; ++i) {
                    const auto& pkg = allPackages[i];
                    if (pkg->getType() == PackageType::AUXILIARY &&
                        usedAux.find(pkg->getName()) == usedAux.end()) {
                        local_res.push_back(pkg);
                    }
                }
            });
        }
        
        for (auto& th : threads) th.join();
        
        std::vector<std::shared_ptr<IPackageBase>> result;
        for (auto& local : local_results) {
            result.insert(result.end(), std::make_move_iterator(local.begin()), std::make_move_iterator(local.end()));
        }
        
        return result;
    }

    /**
     * @brief Обновляет ключ пакета в репозитории
     *
     * @param name        Имя пакета
     * @param oldVersion  Старая версия
     * @param newVersion  Нова версия
     *
     * @return true  Если ключ существовал.
     * @return false Если старый ключ не существовал в репозитории.
     *
     * @note Объект пакет не меняется, меняется только ключ.
     */
    bool updateKey(const std::string& name, size_t oldVersion, size_t newVersion) {
        auto oldKey = std::make_pair(name, oldVersion);
        auto it = packages.find(oldKey);
        if (it == nullptr) return false;

        auto pkg = *it;
        packages.erase(oldKey);

        auto newKey = std::make_pair(name, newVersion);
        packages.insert(newKey, pkg);

        return true;
    }


    /**
     * @brief Получить количество пакетов в репозитории
     * 
     * @return size_t Количество пакетов (включая все версии)
     */
    size_t size() const {
        return packages.size();
    }

    /**
     * @brief Тип итератора для обхода пакетов
     */
    using iterator = Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>>::iterator;
    
    /**
     * @brief Тип константного итератора для обхода пакетов
     */
    using const_iterator = Table<std::pair<std::string, size_t>, std::shared_ptr<IPackageBase>>::const_iterator;


    /**
     * @brief Получить итератор на начало репозитория
     * 
     * @return iterator Итератор на первый элемент
     */
    iterator begin() {
        return packages.begin();
    }


    /**
     * @brief Получить итератор на конец репозитория
     * 
     * @return iterator Итератор на позицию после последнего элемента
     */
    iterator end() {
        return packages.end();
    }

    /**
     * @brief Получить константный итератор на начало репозитория
     * 
     * @return const_iterator Константный итератор на первый элемент
     */
    const_iterator begin() const {
        return packages.begin();
    }

    /**
     * @brief Получить константный итератор на конец репозитория
     * 
     * @return const_iterator Константный итератор на позицию после последнего элемента
     */
    const_iterator end() const {
        return packages.end();
    }
};

#endif // PACKAGEREPOSITORY_H

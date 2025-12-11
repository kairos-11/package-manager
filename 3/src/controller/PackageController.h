#ifndef PACKAGECONTROLLER_H
#define PACKAGECONTROLLER_H

#include "../model/services/PackageManagerService.h"
#include <string>
#include <vector>
#include <memory>



/**
 * @class PackageController
 * @brief Контроллер для управления пакетами, предоставляющий упрощенный интерфейс к бизнес-логике
 * 
 * Класс представляет собой фасад для PackageManagerService, предоставляя
 * более простой и удобный интерфейс для взаимодействия с системой управления пакетами.
 * Инкапсулирует всю бизнес-логику и делегирует вызовы соответствующему сервису.
 * 
 * @note Все методы контроллера являются тонкими обертками над методами PackageManagerService
 * @warning Контроллер не добавляет дополнительную логику, только предоставляет удобный интерфейс
 */
class PackageController {
private:
    PackageManagerService service; /**< Экземпляр сервиса управления пакетами */

public:
    /**
     * @brief Конструктор по умолчанию
     * 
     * Создает контроллер с инициализированным сервисом управления пакетами.
     */
    PackageController() = default;

    /**
     * @brief Добавить пакет в систему
     * 
     * @param package Указатель на добавляемый пакет
     * @return true если пакет успешно добавлен, false в противном случае
     * 
     * @see PackageManagerService::addPackage
     */
    bool addPackage(std::shared_ptr<IPackageBase> package) {
        return service.addPackage(package);
    }
    /**
     * @brief Удалить конкретную версию пакета
     * 
     * @param name Имя удаляемого пакета
     * @param version Версия удаляемого пакета
     * @return true если пакет успешно удален, false в противном случае
     * 
     * @throws std::runtime_error Если пакет установлен или требуется другим пакетом
     * @see PackageManagerService::removePackage
     */
    bool removePackage(const std::string& name, size_t version) {
        return service.removePackage(name, version);
    }
    /**
     * @brief Удалить последнюю версию пакета
     * 
     * @param name Имя удаляемого пакета
     * @return true если пакет успешно удален, false если пакет не найден
     * 
     * @see PackageManagerService::removePackage
     */
    bool removePackage(const std::string& name) {
        return service.removePackage(name);
    }

    /**
     * @brief Установить последнюю версию пакета
     * 
     * @param name Имя устанавливаемого пакета
     * @return true если установка успешна, false если пакет не найден
     * 
     * @see PackageManagerService::installPackage
     */
    bool install(const std::string& name) {
        return service.installPackage(name);
    }
    /**
     * @brief Установить конкретную версию пакета
     * 
     * @param name Имя устанавливаемого пакета
     * @param version Версия устанавливаемого пакета
     * @return true если установка успешна, false если пакет не найден
     * 
     * @throws std::runtime_error Если зависимый пакет не существует
     * @see PackageManagerService::installPackage
     */
    bool install(const std::string& name, size_t version) {
        return service.installPackage(name, version);
    }
    /**
     * @brief Удалить последнюю версию пакета
     * 
     * Удаляет установленный пакет и, при необходимости, неиспользуемые зависимости.
     * 
     * @param name Имя удаляемого пакета
     * @return true если удаление успешно, false если пакет не найден
     * 
     * @see PackageManagerService::uninstallPackage
     */
    bool uninstall(const std::string& name) {
        return service.uninstallPackage(name, true);
    }
    /**
     * @brief Удалить конкретную версию пакета
     * 
     * @param name Имя удаляемого пакета
     * @param version Версия удаляемого пакета
     * @return true если удаление успешно, false если пакет не найден
     * 
     * @see PackageManagerService::uninstallPackage
     */
    bool uninstall(const std::string& name, size_t version) {
        return service.uninstallPackage(name, version, true);
    }

    /**
     * @brief Разделить вспомогательный пакет на части
     * 
     * Создает указанное количество новых пакетов на основе исходного.
     * 
     * @param name Имя разделяемого пакета
     * @param count Количество частей (должно быть больше 1)
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор созданных пакетов
     * 
     * @throws std::invalid_argument Если count <= 1
     * @throws std::runtime_error Если пакет не найден или не является AUXILIARY
     * @see PackageManagerService::splitAuxiliaryPackage
     */
    std::vector<std::shared_ptr<IPackageBase>>
    splitAux(const std::string& name, int count) {
        return service.splitAuxiliaryPackage(name, count);
    }
    /**
     * @brief Объединить несколько пакетов в один
     * 
     * @param names Вектор имен объединяемых пакетов
     * @param newName Имя нового пакета
     * @return std::shared_ptr<IPackageBase> Указатель на созданный пакет или nullptr при ошибке
     * 
     * @throws std::invalid_argument Если список пакетов пуст
     * @throws std::runtime_error Если какой-либо пакет не найден, является EMPTY или пакеты разных типов
     * @see PackageManagerService::mergePackages
     */
    std::shared_ptr<IPackageBase>
    merge(const std::vector<std::string>& names, const std::string& newName) {
        return service.mergePackages(names, newName);
    }

    /**
     * @brief Обновить последнюю версию пакета
     * 
     * @param name Имя обновляемого пакета
     * @return true если обновление выполнено, false если пакет не найден или обновление недоступно
     * 
     * @see PackageManagerService::updatePackage
     */
    bool updatePackage(const std::string& name) {
        return service.updatePackage(name);
    }
    /**
     * @brief Обновить конкретную версию пакета
     * 
     * @param name Имя обновляемого пакета
     * @param version Текущая версия пакета
     * @return true если обновление выполнено, false если пакет не найден или обновление недоступно
     * 
     * @see PackageManagerService::updatePackage
     */
    bool updatePackage(const std::string& name, size_t version) {
        return service.updatePackage(name, version);
    }
    /**
     * @brief Обновить все пакеты в системе
     * 
     * Обновляет все установленные пакеты, имеющие доступные обновления.
     * 
     * @return std::vector<std::string> Вектор строк с информацией об обновлениях
     * 
     * @note Формат строки: "имя updated from vстарая_версия to vновая_версия"
     * @see PackageManagerService::updateSystem
     */
    std::vector<std::string> updateSystem() {
        return service.updateSystem();
    }

    /**
     * @brief Загрузить состояние системы из файла
     * 
     * @param filename Имя файла для загрузки
     * @return true если загрузка успешна
     * 
     * @throws std::runtime_error Если файл не может быть открыт или имеет некорректный формат
     * @see PackageManagerService::loadFromFile
     */
    bool load(const std::string& filename) {
        return service.loadFromFile(filename);
    }
    /**
     * @brief Сохранить состояние системы в файл
     * 
     * @param filename Имя файла для сохранения
     * @return true если сохранение успешно
     * 
     * @throws std::runtime_error Если файл не может быть создан или произошла ошибка записи
     * @see PackageManagerService::saveToFile
     */
    bool save(const std::string& filename) {
        return service.saveToFile(filename);
    }

    /**
     * @brief Получить все пакеты в системе
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор всех пакетов
     * 
     * @see PackageManagerService::getAllPackages
     */
    std::vector<std::shared_ptr<IPackageBase>> getAll() const {
        return service.getAllPackages();
    }

    /**
     * @brief Получить все установленные пакеты
     * 
     * @return std::vector<std::shared_ptr<IPackageBase>> Вектор установленных пакетов
     * 
     * @see PackageManagerService::getInstalledPackages
     */
    std::vector<std::shared_ptr<IPackageBase>> getInstalled() const {
        return service.getInstalledPackages();
    }

    /**
     * @brief Получить информацию о последней версии пакета
     * 
     * @param name Имя пакета
     * @return std::shared_ptr<IPackageBase> Указатель на пакет или nullptr, если не найден
     * 
     * @see PackageManagerService::getPackageInfo
     */
    std::shared_ptr<IPackageBase> getInfo(const std::string& name) const {
        return service.getPackageInfo(name);
    }

    /**
     * @brief Получить информацию о конкретной версии пакета
     * 
     * @param name Имя пакета
     * @param version Версия пакета
     * @return std::shared_ptr<IPackageBase> Указатель на пакет или nullptr, если не найден
     * 
     * @see PackageManagerService::getPackageInfo
     */
    std::shared_ptr<IPackageBase> getInfo(const std::string& name, size_t version) const {
        return service.getPackageInfo(name, version);
    }

    /**
     * @brief WIP Очистить неиспользуемые вспомогательные пакеты
     * 
     * Помечает как не установленные все вспомогательные пакеты,
     * которые не используются ни одним установленным MAIN пакетом.
     * 
     * @see PackageManagerService::cleanUnusedAuxiliaryPackages
     */
    void cleanAux() {
        service.cleanUnusedAuxiliaryPackages();
    }
};

#endif // PACKAGECONTROLLER_H

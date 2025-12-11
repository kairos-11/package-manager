#pragma once

#include "interface/IPackageBase.h"
#include <string>
#include <stdexcept>
#include <memory>
#include <vector>
#include <algorithm>
#include <limits>

/**
 * @class Package
 * @brief Основной класс, представляющий конкретный пакет в системе управления пакетами
 * 
 * Класс Package реализует интерфейс IPackageBase и представляет собой конкретный пакет
 * с основной или вспомогательной функциональностью. Содержит информацию о пакете,
 * его зависимостях, версиях и состоянии установки.
 * 
 * @note Поддерживает два типа пакетов: MAIN (основной) и AUXILIARY (вспомогательный)
 * @see IPackageBase
 */
class Package : public IPackageBase {
private:
    PackageType type; /**< Тип пакета (MAIN или AUXILIARY) */

    std::string name; /**< Имя пакета, должно быть уникальным в системе */
    std::string publisher; /**< Издатель пакета */
    size_t lastVersion; /**< Последняя доступная версия пакета */
    size_t currentVersion; /**< Текущая установленная версия пакета */
    std::vector<std::string> requiredPackageNames; /**< Имена необходимых зависимостей */

    bool installed; /**< Флаг установки пакета */

    std::vector<std::shared_ptr<IPackageBase>> requiredPackageObjects; /**< Указатели на объекты зависимостей */

public:
    /**
     * @brief Конструктор по умолчанию
     * 
     * Создает пакет типа MAIN с нулевыми версиями, не установленный.
     * Все строковые поля инициализируются пустыми значениями.
     */
    Package() : type(PackageType::MAIN), lastVersion(0), currentVersion(0), installed(false) {};

    /**
     * @brief Основной конструктор со всеми параметрами
     * 
     * Создает пакет с указанными характеристиками.
     * 
     * @param type Тип пакета (PackageType::MAIN или PackageType::AUXILIARY)
     * @param name Имя пакета
     * @param publisher Издатель пакета
     * @param lastVersion Последняя доступная версия
     * @param currentVersion Текущая установленная версия
     * @param names Вектор имен зависимых пакетов
     * @param objects Вектор указателей на объекты зависимых пакетов
     * @param installed Флаг установки пакета
     */
    Package(PackageType type, std::string name, std::string publisher, 
            size_t lastVersion, size_t currentVersion, 
            std::vector<std::string> names, 
            std::vector<std::shared_ptr<IPackageBase>> objects, 
            bool installed)
        : type(type), name(name), publisher(publisher), lastVersion(lastVersion), 
          installed(installed), currentVersion(currentVersion), 
          requiredPackageNames(names), requiredPackageObjects(objects) {};

    /**
     * @brief Упрощенный конструктор для основного пакета
     * 
     * Создает основной пакет (PackageType::MAIN) с указанными характеристиками.
     * Пакет создается как не установленный.
     * 
     * @param name Имя пакета
     * @param publisher Издатель пакета
     * @param last Последняя доступная версия
     * @param current Текущая установленная версия
     */
    Package(std::string name, std::string publisher, size_t last, size_t current)
        : type(PackageType::MAIN), name(name), publisher(publisher), 
          lastVersion(last), currentVersion(current), installed(false) {};

    /**
     * @brief Получить тип пакета
     * 
     * Возвращает тип пакета (MAIN или AUXILIARY).
     * 
     * @return PackageType Тип пакета
     */
    PackageType getType() const override {
        return type;
    }

    /**
     * @brief Получить имя пакета
     * 
     * Возвращает строковое представление имени пакета.
     * 
     * @return std::string Имя пакета
     */
    std::string getName() const override {
        return name;
    }

    /**
     * @brief Получить версию пакета
     * 
     * Возвращает текущую установленную версию пакета.
     * 
     * @return size_t Текущая версия пакета
     */
    size_t getVersion() const override {
        return currentVersion;
    }

    /**
     * @brief Проверить, установлен ли пакет
     * 
     * Проверяет текущее состояние установки пакета.
     * 
     * @return bool true - если пакет установлен, false - в противном случае
     */
    bool isInstalled() const override {
        return installed;
    }

    /**
     * @brief Установить статус установки пакета
     * 
     * Изменяет состояние установки пакета.
     * 
     * @param new_installed Новое состояние установки: true - установлен, false - не установлен
     */
    void setInstalled(bool new_installed) override {
        installed = new_installed;
    }

    /**
     * @brief Интерактивный ввод данных пакета
     * 
     * Запрашивает у пользователя ввод всех характеристик пакета через потоки ввода/вывода.
     * 
     * @param is Поток ввода для чтения данных от пользователя
     * @param os Поток вывода для отображения подсказок пользователю
     * 
     * @note Очищает буфер ввода перед чтением строковых значений
     * 
     * @throws std::runtime_error Если ввод данных прерван неожиданным образом
     */
    void input(std::istream& is, std::ostream& os) override {
        os << "Enter package type (0-MAIN, 1-AUXILIARY): ";
        int typeInput;
        is >> typeInput;
        type = static_cast<PackageType>(typeInput);
        
        os << "Enter package name: ";
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, name);
        
        os << "Enter publisher: ";
        std::getline(is, publisher);
        
        os << "Enter current version: ";
        is >> currentVersion;
        
        os << "Enter last available version: ";
        is >> lastVersion;
        
        os << "Is installed? (0-No, 1-Yes): ";
        int installedInput;
        is >> installedInput;
        installed = (installedInput == 1);
        
        requiredPackageNames.clear();
        requiredPackageObjects.clear();
        
        os << "Enter number of required packages: ";
        size_t num;
        is >> num;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        for (size_t i = 0; i < num; ++i) {
            os << "Enter name of required package #" << (i + 1) << ": ";
            std::string requiredName;
            std::getline(is, requiredName);
            requiredPackageNames.push_back(requiredName);
        }
    }

    /**
     * @brief Вывод информации о пакете
     * 
     * Записывает отформатированную информацию о пакете в указанный поток вывода.
     * 
     * @param os Поток вывода для записи информации о пакете
     * 
     * Формат вывода:
     * - Package Type: MAIN/AUXILIARY
     * - Name: имя_пакета
     * - Publisher: издатель
     * - Current Version: текущая_версия
     * - Last Version: последняя_версия
     * - Installed: Yes/No
     * - Required Packages (количество): список зависимостей
     */
    void output(std::ostream& os) override {
        os << "Package Type: " 
           << (type == PackageType::MAIN ? "MAIN" : 
               type == PackageType::AUXILIARY ? "AUXILIARY" : "UNKNOWN")
           << std::endl;
        os << "Name: " << name << std::endl;
        os << "Publisher: " << publisher << std::endl;
        os << "Current Version: " << currentVersion << std::endl;
        os << "Last Version: " << lastVersion << std::endl;
        os << "Installed: " << (installed ? "Yes" : "No") << std::endl;
        
        os << "Required Packages (" << requiredPackageNames.size() << "):" << std::endl;
        for (size_t i = 0; i < requiredPackageNames.size(); ++i) {
            os << "  " << (i + 1) << ". " << requiredPackageNames[i];
            if (i < requiredPackageObjects.size() && requiredPackageObjects[i]) {
                os << " [Object available]";
            }
            os << std::endl;
        }
    }

    /**
     * @brief Загрузить данные пакета из файла
     * 
     * Десериализует данные пакета из указанного потока ввода.
     * Ожидает следующий формат данных:
     * - Имя пакета
     * - Издатель
     * - Текущая версия
     * - Последняя версия
     * - Флаг установки (1/0)
     * - Количество зависимостей
     * - Список имен зависимостей
     * 
     * @param is Поток ввода для чтения сериализованных данных
     * 
     * @throws std::runtime_error Если достигнут конец файла до завершения чтения всех полей
     * @throws std::invalid_argument Если числовые значения имеют некорректный формат
     */
    void load_file(std::istream& is) override {
        auto read_non_empty = [&](std::string &out)->bool {
            while (std::getline(is, out)) {
                if (!out.empty()) return true;
            }
            return false;
        };

        std::string line;
        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading package name");
        name = line;

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading publisher");
        publisher = line;

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading currentVersion");
        currentVersion = static_cast<size_t>(std::stoull(line));

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading lastVersion");
        lastVersion = static_cast<size_t>(std::stoull(line));

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading installed flag");
        installed = (line == "1");

        if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading numRequirements");
        size_t numRequirements = static_cast<size_t>(std::stoull(line));

        requiredPackageNames.clear();
        requiredPackageObjects.clear();
        for (size_t i = 0; i < numRequirements; ++i) {
            if (!read_non_empty(line)) throw std::runtime_error("Unexpected EOF reading dependency name");
            requiredPackageNames.push_back(line);
        }
    }

    /**
     * @brief Экспортировать данные пакета в файл
     * 
     * Сериализует данные пакета в указанный поток вывода.
     * Формат записи соответствует формату чтения в load_file():
     * - Числовой тип пакета
     * - Имя пакета
     * - Издатель
     * - Текущая версия
     * - Последняя версия
     * - Флаг установки (1/0)
     * - Количество зависимостей
     * - Список имен зависимостей
     * 
     * @param os Поток вывода для записи сериализованных данных
     */
    void export_file(std::ostream& os) override {
        os << static_cast<int>(type) << std::endl;
        os << name << std::endl;
        os << publisher << std::endl;
        os << currentVersion << std::endl;
        os << lastVersion << std::endl;
        os << (installed ? 1 : 0) << std::endl;
        os << requiredPackageNames.size() << std::endl;
        for (const auto& req : requiredPackageNames) {
            os << req << std::endl;
        }
    }

    /**
     * @brief Проверить наличие доступных обновлений
     * 
     * Сравнивает текущую версию с последней доступной версией.
     * 
     * @return bool true - если lastVersion > currentVersion, false - в противном случае
     */
    bool isUpdateAvailable() const {
        return lastVersion > currentVersion;
    }
    
    /**
     * @brief Получить разницу между версиями
     * 
     * Вычисляет разницу между последней доступной и текущей версией.
     * 
     * @return size_t Количество доступных обновлений (0, если обновлений нет)
     */
    size_t getUpdateDifference() const {
        return lastVersion > currentVersion ? lastVersion - currentVersion : 0;
    }

    /**
     * @brief Добавить зависимый пакет
     * 
     * Добавляет имя зависимого пакета и, опционально, указатель на его объект.
     * 
     * @param packageName Имя зависимого пакета
     * @param packageObj Указатель на объект зависимого пакета (по умолчанию nullptr)
     */
    void addRequiredPackage(const std::string& packageName, std::shared_ptr<IPackageBase> packageObj = nullptr) {
        requiredPackageNames.push_back(packageName);
        requiredPackageObjects.push_back(packageObj);
    }
    
    /**
     * @brief Удалить зависимый пакет
     * 
     * Удаляет зависимый пакет по имени. Удаляет как имя, так и соответствующий объект.
     * 
     * @param packageName Имя удаляемого зависимого пакета
     * @return bool true - если пакет найден и удален, false - в противном случае
     */
    bool removeRequiredPackage(const std::string& packageName) {
        auto it = std::find(requiredPackageNames.begin(), requiredPackageNames.end(), packageName);
        if (it != requiredPackageNames.end()) {
            size_t index = std::distance(requiredPackageNames.begin(), it);
            requiredPackageNames.erase(it);
            
            if (index < requiredPackageObjects.size()) {
                requiredPackageObjects.erase(requiredPackageObjects.begin() + index);
            }
            return true;
        }
        return false;
    }
    
    /**
     * @brief Проверить разрешены ли все зависимости
     * 
     * Проверяет, что для всех имен зависимостей установлены соответствующие объекты.
     * 
     * @return bool true - если все зависимости разрешены (имеют объекты), false - в противном случае
     */
    bool areAllRequirementsResolved() const {
        return std::all_of(requiredPackageObjects.begin(), requiredPackageObjects.end(),
                          [](const std::shared_ptr<IPackageBase>& pkg) { return pkg != nullptr; });
    }
    
    /**
     * @brief Разрешить зависимость
     * 
     * Устанавливает объект для существующей зависимости по имени.
     * 
     * @param packageName Имя зависимого пакета
     * @param packageObj Указатель на объект зависимого пакета
     * @return bool true - если зависимость найдена и разрешена, false - в противном случае
     */
    bool resolveRequiredPackage(const std::string& packageName, std::shared_ptr<IPackageBase> packageObj) {
        for (size_t i = 0; i < requiredPackageNames.size(); ++i) {
            if (requiredPackageNames[i] == packageName) {
                if (i < requiredPackageObjects.size()) {
                    requiredPackageObjects[i] = packageObj;
                } else {
                    requiredPackageObjects.push_back(packageObj);
                }
                return true;
            }
        }
        return false;
    }


    /**
     * @brief Получить издателя пакета
     * 
     * @return std::string Издатель пакета
     */
    std::string getPublisher() const { return publisher; }
    
    /**
     * @brief Получить последнюю доступную версию
     * 
     * @return size_t Последняя доступная версия пакета
     */
    size_t getLastVersion() const { return lastVersion; }
    
    /**
     * @brief Получить текущую установленную версию
     * 
     * @return size_t Текущая установленная версия пакета
     */
    size_t getCurrentVersion() const { return currentVersion; }
    
    /**
     * @brief Получить список имен зависимостей
     * 
     * Возвращает константную ссылку на вектор имен зависимых пакетов.
     * 
     * @return const std::vector<std::string>& Вектор имен зависимостей
     */
    const std::vector<std::string>& getRequiredPackageNames() const { return requiredPackageNames; }
    
    /**
     * @brief Получить список объектов зависимостей
     * 
     * Возвращает константную ссылку на вектор указателей на объекты зависимых пакетов.
     * 
     * @return const std::vector<std::shared_ptr<IPackageBase>>& Вектор объектов зависимостей
     */
    const std::vector<std::shared_ptr<IPackageBase>>& getRequiredPackageObjects() const { return requiredPackageObjects; }

    /**
     * @brief Установить имя пакета
     * 
     * @param newName Новое имя пакета
     */
    void setName(const std::string& newName) { name = newName; }
    
    /**
     * @brief Установить издателя пакета
     * 
     * @param newPublisher Новый издатель пакета
     */
    void setPublisher(const std::string& newPublisher) { publisher = newPublisher; }
    
    /**
     * @brief Установить последнюю доступную версию
     * 
     * @param version Новая последняя доступная версия
     */
    void setLastVersion(size_t version) { lastVersion = version; }
    
    /**
     * @brief Установить текущую установленную версию
     * 
     * @param version Новая текущая установленная версия
     */
    void setCurrentVersion(size_t version) { currentVersion = version; }
    
    /**
     * @brief Установить тип пакета
     * 
     * @param newType Новый тип пакета (MAIN или AUXILIARY)
     */
    void setType(PackageType newType) { type = newType; }
};
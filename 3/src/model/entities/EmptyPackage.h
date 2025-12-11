#ifndef EMPTYPACKAGE_H
#define EMPTYPACKAGE_H

#include "interface/IPackageBase.h"
#include <string>
#include <stdexcept>
#include <memory>
#include <limits>

/**
 * @class EmptyPackage
 * @brief Класс, представляющий "пустой" пакет, который ссылается на другой существующий пакет
 * 
 * EmptyPackage является специальным типом пакета, который не содержит собственной функциональности,
 * но ссылается на другой пакет в системе. Используется для представления зависимостей или
 * зарезервированных слотов в системе управления пакетами.
 * 
 * @note Наследует интерфейс IPackageBase и реализует все его виртуальные методы.
 * @warning Все операции над EmptyPackage делегируются связанному пакету (если он установлен).
 */
class EmptyPackage : public IPackageBase {
private:
    std::shared_ptr<IPackageBase> linkedPackage; /**< Указатель на связанный пакет, если он загружен в систему */
    std::string linkedPackageName;               /**< Имя связанного пакета (без суффикса) */
    std::string name;                            /**< Имя EmptyPackage: linkedPackageName + " (EMPTY)" */
    const PackageType type = PackageType::EMPTY; /**< Тип пакета, всегда равен PackageType::EMPTY */

    /**
     * @brief Обновляет собственное имя пакета на основе имени связанного пакета
     * 
     * Формирует имя в формате: "имя_связанного_пакета (EMPTY)"
     * Вызывается автоматически при изменении linkedPackageName
     */
    void updateOwnName() {
        name = linkedPackageName + " (EMPTY)";
    }

public:
    /**
     * @brief Конструктор по умолчанию
     * 
     * Создает пустой пакет без связанного пакета. Для корректной работы
     * требуется последующая установка связанного пакета через setLinkedPackage()
     * или загрузка через load_file().
     */
    EmptyPackage() = default;

    /**
     * @brief Конструктор с передачей связанного пакета
     * 
     * Создает EmptyPackage, который ссылается на указанный пакет.
     * 
     * @param pkg Указатель на пакет, на который будет ссылаться EmptyPackage
     * 
     * @throws std::runtime_error Если передан нулевой указатель
     */
    explicit EmptyPackage(std::shared_ptr<IPackageBase> pkg)
        : linkedPackage(std::move(pkg))
    {
        if (!linkedPackage)
            throw std::runtime_error("EmptyPackage requires non-null linked package");

        linkedPackageName = linkedPackage->getName();
        updateOwnName();
    }

    /**
     * @brief Конструктор с передачей имени связанного пакета
     * 
     * Создает EmptyPackage, который будет ссылаться на пакет с указанным именем.
     * Сам связанный пакет может быть установлен позже через setLinkedPackage().
     * 
     * @param linked Имя пакета, на который будет ссылаться EmptyPackage
     */
    explicit EmptyPackage(const std::string& linked)
        : linkedPackage(nullptr),
          linkedPackageName(linked)
    {
        updateOwnName();
    }

    /**
     * @brief Получить тип пакета
     * 
     * Всегда возвращает PackageType::EMPTY.
     * 
     * @return PackageType Тип пакета, всегда PackageType::EMPTY
     */
    PackageType getType() const override {
        return type;
    }

    /**
     * @brief Получить имя пакета
     * 
     * Возвращает имя в формате: "имя_связанного_пакета (EMPTY)"
     * 
     * @return std::string Имя EmptyPackage
     */
    std::string getName() const override {
        return name;
    }

    /**
     * @brief Получить версию пакета
     * 
     * Возвращает версию связанного пакета, если он установлен.
     * Если связанный пакет не установлен, возвращает 0.
     * 
     * @return size_t Версия связанного пакета или 0
     */
    size_t getVersion() const override {
        return linkedPackage ? linkedPackage->getVersion() : 0;
    }

    /**
     * @brief Проверить, установлен ли пакет
     * 
     * Проверяет статус установки связанного пакета.
     * Если связанный пакет не установлен, возвращает false.
     * 
     * @return bool true - если связанный пакет установлен, false - в противном случае
     */
    bool isInstalled() const override {
        return linkedPackage ? linkedPackage->isInstalled() : false;
    }

    /**
     * @brief Установить статус установки пакета
     * 
     * Устанавливает статус установки связанного пакета.
     * Если связанный пакет не установлен, метод ничего не делает.
     * 
     * @param installed Новое состояние установки: true - установлен, false - не установлен
     */
    void setInstalled(bool installed) override {
        if (linkedPackage)
            linkedPackage->setInstalled(installed);
    }

    /**
     * @brief Интерактивный ввод данных пакета
     * 
     * Запрашивает у пользователя имя связанного пакета через потоки ввода/вывода.
     * После ввода имени обновляет внутреннее состояние пакета.
     * 
     * @param is Поток ввода для чтения данных от пользователя
     * @param os Поток вывода для отображения подсказок пользователю
     * 
     * @note Очищает буфер ввода перед чтением новой строки
     */
    void input(std::istream& is, std::ostream& os) override {
        os << "Linked package name: ";
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(is, linkedPackageName);
        updateOwnName();
    }

    /**
     * @brief Вывод информации о пакете
     * 
     * Записывает отформатированную информацию о EmptyPackage в указанный поток вывода.
     * 
     * @param os Поток вывода для записи информации о пакете
     * 
     * Формат вывода:
     * Package Type: EMPTY
     * Name: имя (EMPTY)
     * Linked Package: имя_связанного_пакета
     * Linked Version: версия_связанного_пакета или <unknown>
     */
    void output(std::ostream& os) override {
        os << "Package Type: EMPTY\n";
        os << "Name: " << name << "\n";
        os << "Linked Package: " << linkedPackageName << "\n";

        if (linkedPackage)
            os << "Linked Version: " << linkedPackage->getVersion() << "\n";
        else
            os << "Linked Version: <unknown>\n";
    }

    /**
     * @brief Загрузить данные пакета из файла
     * 
     * Читает имя связанного пакета из потока ввода.
     * Устанавливает связанный пакет в nullptr (не загружает сам пакет).
     * 
     * @param is Поток ввода для чтения данных пакета
     * 
     * @throws std::runtime_error Если достигнут конец файла до чтения данных
     */
    void load_file(std::istream& is) override {
        std::string line;
        while (std::getline(is, line)) {
            if (!line.empty()) {
                linkedPackageName = line;
                linkedPackage = nullptr;
                updateOwnName();
                return;
            }
        }
        throw std::runtime_error("Unexpected EOF while reading EmptyPackage linkedPackageName");
    }

    /**
     * @brief Экспортировать данные пакета в файл
     * 
     * Сериализует данные EmptyPackage в указанный поток вывода.
     * Формат записи:
     * - Первая строка: числовое представление типа пакета (PackageType::EMPTY)
     * - Вторая строка: имя связанного пакета
     * 
     * @param os Поток вывода для записи сериализованных данных
     */
    void export_file(std::ostream& os) override {
        os << static_cast<int>(type) << "\n";
        os << linkedPackageName << "\n";
    }

    /**
     * @brief Получить имя связанного пакета
     * 
     * Возвращает имя пакета, на который ссылается EmptyPackage.
     * 
     * @return std::string Имя связанного пакета (без суффикса "(EMPTY)")
     */
    std::string getLinkedPackageName() const {
        return linkedPackageName;
    }

    /**
     * @brief Получить указатель на связанный пакет
     * 
     * Возвращает shared_ptr на связанный пакет, если он был установлен.
     * Если связанный пакет не установлен, возвращает nullptr.
     * 
     * @return std::shared_ptr<IPackageBase> Указатель на связанный пакет или nullptr
     */
    std::shared_ptr<IPackageBase> getLinkedPackage() const {
        return linkedPackage;
    }

    /**
     * @brief Установить связанный пакет
     * 
     * Устанавливает указатель на пакет, на который будет ссылаться EmptyPackage.
     * Обновляет имя связанного пакета на основе имени нового пакета.
     * 
     * @param pkg Указатель на пакет, который будет связан с EmptyPackage
     */
    void setLinkedPackage(std::shared_ptr<IPackageBase> pkg) {
        linkedPackage = std::move(pkg);
    }

};

#endif // EMPTYPACKAGE_H
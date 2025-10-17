//
// Created by kairos on 10/2/25.
//

#ifndef INC_2_CONTAINER_H
#define INC_2_CONTAINER_H

#include <string>
#include <cmath>
#include "CargoCategory.h"

/**
 * @brief Класс, представляющий грузовой контейнер.
 *
 * Контейнер хранит данные о названии, весе, объёме, максимальном объёме
 * и категории груза. Поддерживает операции изменения характеристик,
 * добавления груза и перегрузки между контейнерами.
 */
class Container {
private:
    std::string name;          ///< Название груза.
    double weight;             ///< Текущий вес.
    double volume;             ///< Текущий объём.
    double maxVolume;          ///< Максимальный объём.
    CargoCategory category;    ///< Категория груза.

public:
    /**
     * @brief Конструктор по умолчанию.
     *
     * Создаёт пустой контейнер с неизвестным названием.
     */
    Container();

    /**
     * @brief Конструктор контейнера с весом и объёмом.
     * @param weight Вес груза.
     * @param volume Объём груза.
     *
     * @throws std::invalid_argument Если вес или объём отрицательные, или только один из них нулевой.
     */
    explicit Container(double weight, double volume);

    /**
     * @brief Полный конструктор контейнера.
     * @param name Название груза.
     * @param weight Вес груза.
     * @param volume Объём груза.
     * @param maxVolume Максимальный объём контейнера.
     * @param category Категория груза.
     *
     * @throws std::invalid_argument Если вес или объём отрицательные, или только один из них нулевом maxVolume.
     */
    Container(const std::string& name, double weight, double volume, double maxVolume, CargoCategory category);

    /**
     * @brief Вывод информации о контейнере в поток.
     * @param os Поток вывода.
     * @return Ссылка на поток вывода.
     */
    std::ostream& print(std::ostream& os) const;

    friend std::ostream& operator<<(std::ostream& os, const Container& c);

    /// Проверяет, равен ли вес нулю.
    bool isWeightZero() const { return std::abs(weight) < std::numeric_limits<double>::epsilon(); };
    /// Проверяет, равен ли объём нулю.
    bool isVolumeZero() const { return std::abs(volume) < std::numeric_limits<double>::epsilon(); };
    /// Проверяет, равен ли максимальный объём нулю.
    bool isMaxVolumeZero() const { return std::abs(maxVolume) < std::numeric_limits<double>::epsilon(); };

    /// Возвращает название груза.
    std::string getName() const { return name; }
    /// Возвращает вес.
    double getWeight() const { return weight; }
    /// Возвращает текущий объём.
    double getVolume() const { return volume; }
    /// Возвращает максимальный объём.
    double getMaxVolume() const { return maxVolume; }
    /// Возвращает категорию груза.
    CargoCategory getCategory() const { return category; }

    /**
     * @brief Вычисляет плотность груза.
     * @return Плотность (вес/объём) или 0.0, если объём равен нулю.
     */
    double getDensity() const;

    /**
     * @brief Устанавливает название груза
     * @param name Название груза
     * @return Ссылка на контейнер
     * @throws std::invalid_argument Если имя пустое
     */
    Container &setName(const std::string& name);
    /**
     * @brief Устанавливает вес груза, если он нулевой - меняет категорию груза на Empty
     * @param weight Название груза
     * @return Ссылка на контейнер
     * @throws std::invalid_argument Если груз отрицательный
     */
    Container &setWeight(double weight);
    /**
     * @brief Устанавливает объем груза, если он нулевой - меняет категорию груза на Empty
     * @param volume Объем груза
     * @return Ссылка на контейнер
     * @throws std::invalid_argument Если объем отрицательный
     */
    Container &setVolume(double volume);
    /**
     * @brief Устанавливает максимальный объем контейнера
     * @param maxVolume Максимальный объем контейнера
     * @return Ссылка на контейнер
     * @throws std::invalid_argument Если объем отрицательный
     */
    Container &setMaxVolume(double maxVolume);
    /**
     * @brief Устанавливает категорию груза
     * @param category Название груза
     * @return Ссылка на контейнер
     */
    Container &setCategory(CargoCategory category);

    /**
     * @brief Перегружает часть веса в другой контейнер.
     * @param other Контейнер-получатель.
     * @param weight Вес для перегрузки.
     * @return Оставшийся вес в исходном контейнере.
     *
     * @throws std::invalid_argument Если условия перегрузки нарушены.
     */
    double reloadWeight(Container& other, double weight);

    /**
     * @brief Добавляет вес в контейнер.
     * @param weight Добавляемый вес.
     * @return Новый вес контейнера.
     *
     * @throws std::invalid_argument Если вес некорректный или контейнер переполнен.
     */
    double addWeight(double weight);

    /**
     * @brief Оператор ввода контейнера из потока.
     * @param is Поток ввода.
     * @param container Контейнер.
     * @return Ссылка на поток.
     */
    friend std::istream& operator>>(std::istream& is, Container& container);

    /**
     * @brief Оператор перегрузки содержимого из одного контейнера в другой.
     * @param from Источник.
     * @param to Приёмник.
     * @return Ссылка на контейнер-приёмник.
     * @throws std::invalid_argument Если контейнер переполнен или пуст, или нарушены правила перегрузки.
     */
    friend Container& operator>>(Container& from, Container& to);

    /**
     * @brief Оператор вывода информации о контейнере в поток.
     * @param os Поток вывода.
     * @param c Контейнер.
     * @return Ссылка на поток.
     */
    friend std::ostream& operator<<(std::ostream& os, const Container& c);
};

#endif //INC_2_CONTAINER_H

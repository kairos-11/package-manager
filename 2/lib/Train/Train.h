//
// Created by kairos on 10/11/25.
//

#ifndef LAB2_TRAIN_H
#define LAB2_TRAIN_H

#include "../Vector/MyVector.h"
#include "../Container/Container.h"


/**
 * @brief Класс, представляющий грузовой поезд.
 *
 * Грузовой поезд содержит вектор из грузовых контейнеров Container,
 * содержит максимальную грузоподъемность и максимальный объем каждого контейнера.
 */
class Train
{
private:
    MyVector<Container> train;          ///< Вектор контейнеров.
    double maxTrainWeight;              ///< Максимальная грузоподъемность.
    double maxCargoVolume;              ///< Максимальный объем контейнера в поезде.
public:
    /**
     * @brief Конструктор по умолчанию.
     *
     * Создает пустой поезд с нулевыми характеристиками.
     */
    Train();


    /**
     * @brief Инициализирующий конструктор по двум характеристикам.
     * @param maxTrainWeight Максимальная грузоподъемность.
     * @param maxCargoVolume Максимальный объем контейнера в поезде.
     */
    explicit Train(double maxTrainWeight, double maxCargoVolume);


    /**
     * @brief Инициализирующий конструктор, с инициализацией одним контейнером и характеристикам
     * @param container Ссылка на контейнер.
     * @param maxTrainWeight Максимальная грузоподъемность поезда.
     * @param maxCargoVolume Максимальный объем контейнера в поезде.
     * @throws std::invalid_argument При некорректном весе или объеме контейнера.
     */
    Train(const Container& container, double maxTrainWeight, double maxCargoVolume);


    /**
     * @brief Инициализирующий конструктор, с инициализацией вектором контейнеров.
     * @param containers Ссылка на вектор контейнеров.
     * @param maxTrainWeight Максимальная грузоподъемность контейнера.
     * @param maxCargoVolume Максимальный объем контейнера.
     * @throws std::invalid_argument При некорректном сумарном весе контейнеров или объеме.
     */
    Train(const MyVector<Container>& containers, double maxTrainWeight, double maxCargoVolume);


    /**
     * @brief Копирующий конструктор.
     * @param other Ссылка на объект Train, откуда копируется информация.
     */
    Train(const Train& other);


    /**
     * @brief Перемещающий конструктор.
     * @param other Ссылка rvalue на существующий объект Train.
     */
    Train(Train&& other) noexcept;

    /// Деструктор Train.
    ~Train();

    /**
     * @brief Метод вывода информации о контейнере в поток.
     * @param os Поток вывода.
     * @return Ссылка на поток вывода.
     */
    std::ostream &print(std::ostream &os) const;


    /**
     * @brief Оператор вывода поезда в поток.
     * @param os Поток вывода.
     * @param train Ссылка на экземпляр класса Train.
     * @return Ссылка на поток вывода
     */
    friend std::ostream& operator<<(std::ostream& os, const Train& train);
    /**
     * @brief Оператор ввода поезда из потока.
     * @param is Поток ввода.
     * @param train Ссылка на экземпляр класса Train.
     * @return Ссылка на поток ввода
     */
    friend std::istream& operator>>(std::istream& is, Train& train);


    /**
     * @brief Оператор присваивания сложения, добавляет новый контейнер к поезду.
     * @param container Контейнер, который добавляется к поезду.
     * @return Ссылка на измененный объект Train.
     * @throws std::invalid_argument Если объем контейнера > максимально допустимого
     * или при добавлении контейнера, суммарный вес превысит грузоподъемность.
     */
    Train& operator+=(const Container& container);


    /**
     * @brief Оператор копирования экземпляра Train.
     * @param other Экзмепляр поезда, откуда копируется информация.
     * @return Ссылка на измененный объект Train.
     */
    Train& operator=(const Train& other);

    /**
     * @brief Оператор перемещения экземпляра Train.
     * @param other Экземпляр поезда, откуда перемещается информация.
     * @return Ссылка на измененный объект Train.
     */
    Train& operator=(Train&& other) noexcept;


    /**
     * @brief Оператор индексирования.
     * @param index Индекс контейнера в поезде, к которому нужно обратиться.
     * @return Ссылка на контейнер из поезда по индексу.
     * @throws std::out_of_range При индексе, выходящему за пределы вектора поезда.
     */
    Container& operator[](size_t index);

    /**
     * @brief Константный оператор индексирования.
     * @param index Индекс контейнера в поезде, к которому нужно обратиться по индексу
     * @return Ссылка на контейнер из поезда по индекс.
     * @throws std::out_of_range При индексе, выходящему за пределы вектора поезда.
     */
    const Container& operator[](size_t index) const;


    /**
     * @brief Метод удаления
     * @param index Индекс контейнера в поезде, который нужно удалить.
     * @return Ссылка на измененный объект Train.
     * @throws std::invalid_argument При индексе, выходящему за пределы вектора поезда.
     */
    Train& remove(size_t index);

    /// Возвращает грузоподъемность поезда.
    [[nodiscard]] double getMaxTrainWeight() const;
    /// Возвращает максимальный объем контейнера.
    [[nodiscard]] double getMaxCargoVolume() const;
    /// Возвращает количество контейнеров в поезде.
    [[nodiscard]] size_t getContainersCount() const;
    /// Возвращает суммарный вес груза в поезде.
    [[nodiscard]] double getSumWeight() const;
    /** @brief Вычисление центра массы поезда. Единица измерения - вагоны.
     * @throws std::invalid_argument При отстуствии контейнеров в поезде.
     * @return Центр массы поезда в контейнерах.
    */
    double getMassCenter() const;

    /**
     * @brief Устанавливает грузоподъемность поезда.
     * @param maxTrainWeight Новая грузоподъемность поезда.
     * @return Ссылка на измененный поезд Train.
     * @throws std::invalid_argument При некорректном переданном аргументе.
     */
    Train& setMaxTrainWeight(double maxTrainWeight);
    /**
     * @brief Устанавливает максимальный объем контейнера в поезде.
     * @param maxCargoVolume Новый максимальный объем контейнера в поезде.
     * @return Ссылка на измененный поезд Train.
     * @throws std::invalid_argument При некорректном переданном аргументе.
     */
    Train& setMaxCargoVolume(double maxCargoVolume);

    /**
     * @brief Минимизация количества контейнеров за счёт перегрузки груза между ними и удаления пустых контейнеров.
     * @return Ссылка на измененный поезд Train.
     */
    Train& minimizeTrain();

    /**
    * @brief Обеспечение безопасность транспортировки опасных грузов — между двумя контейнерами
    * с опасным грузом должно находиться не менее двух контейнеров с безопасным грузом
     * @return Ссылка на измененный поезд Train.
     */
    Train& ensureSafety();
};


#endif //LAB2_TRAIN_H
#pragma once
#include <string>
#include <compare>

/**
 * @class Recources
 * @brief Класс для представления ресурса с производством, потреблением и ценой
 * 
 * Класс описывает ресурс и поддерживает основные операции объединение, увеличение объёма
 * и другие.
 */
class Recource {
    private:
        std::string name; ///< Наименование ресурса
        int consumption; ///< Потребление ресурса (кг/день)
        int production; ///< Производство ресурса (кг/день)
        int price; ///< Цена ресурса (у.е./кг)
    public:
        /**
         * @brief Конструктор по умолчанию
         * @details Инициализирует все поля нулевыми значениями
         */
        Recource();

        /**
         * @brief Полный конструктор
         * @param name_init Наименование ресурса
         * @param consumption_init Потребление ресурса (кг/день)
         * @param production_init Производство ресурса (кг/день)
         * @param price_init Цена ресурса (у.е./кг)
         */
        Recource(std::string name_init, int consumption_init, int production_init, int price_init);

        /**
         * @brief Конструктор с наименованием и ценой
         * @param name_init Наименование ресурса
         * @param price_init Цена ресурса (у.е./кг)
         */
        Recource(std::string name_init, int price_init);

        /**
         * @brief Получить наименование ресурса
         * @return Наименование ресурса
         */
        std::string get_name() const;

        /**
         * @brief Получить потребление ресурса
         * @return Потребление ресурса (кг/день)
         */
        int get_consumption() const;

        /**
         * @brief Получить производтсво ресурса
         * @return Производство (кг/день)
         */
        int get_production() const;

        /**
         * @brief Получить цену ресурса
         * @return Цена ресурса (у.е./кг)
         */
        int get_price() const;

        /**
         * @brief Установить наименование ресурса
         * @param new_name Новое наименование ресурса
         */
        void set_name(const std::string new_name);

        /**
         * @brief Установить потребление ресурса
         * @param new_consumption Новое потребление ресурса (кг/день)
         */
        void set_consumption(const int new_consumption);

        /**
         * @brief Установить производство ресурса
         * @param new_production Новое производство ресурса (кг/день)
         */
        void set_production(const int new_production);

        /**
         * @brief Установить цену ресусрса
         * @param new_price Новая цена ресурса (у.е./кг)
         */
        void set_price(const int new_price);

        /**
         * @brief Оператор сложения двух ресурсов
         * @param rec2 Второй ресурс для сложения
         * @return Новый ресурс с суммированными характеристиками
         * @throws std::invalid_argument если ресурсы имеют разные наименования
         */
        Recource operator +(const Recource &rec2);

        /**
         * @brief Оператор сравнения
         * @param obj Другой ресурс, с которым будем сравнивать
         * @return Результат стравнения наименований
         */
        std::strong_ordering operator <=>(const Recource &obj) const;

        /**
         * @brief Посчитать недельную прибыль (за 7 дней) данного ресурса
         * @return Прибыль данного ресурса за 7 дней (y. e.)
         * @details Прибыль расчитывается от минимального из производства и потребления
         */
        int profit_week() const;

        /**
         * @brief Оператор увеличения производства и потребления на коэффициент
         * @param n Параметр, задающий во сколько раз увеличить производство и потребление
         * @details Увеличивает потребление и производство данного ресурса в n раз
         */
        void operator *(int n);

        /**
         * @brief Оператор присваивания (копирующий)
         * @param other_rec Ресурс, с которого будет производиться окпирвоание
         * @return Ссылка на текущий объект
         */
        const Recource &operator=(const Recource &other_rec);
};

/**
 * @brief Оператор вывода ресурса в поток
 * @param os Выходной поток
 * @param rec Ресурс, который хотим вывести
 * @return Ссылка на выходной поток
 */
std::ostream& operator << (std::ostream &os, const Recource &rec);

/**
 * @brief Оператор ввода ресурса из потока
 * @param is входной поток
 * @param rec Ресурс для заполнения
 * @return Ссылка на входной поток
 */
std::istream& operator >> (std::istream &is, Recource &rec);
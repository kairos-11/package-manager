#pragma once

#include <vector>
#include <string>

#include "recource.h"

/**
 * @class Table_recource
 * @brief Класс, представляющий упорядоченную таблицу ресурсов
 * 
 * Данный класс позволяет производить операции поиска, добавления,
 * удаления и другие операции над заданной таблицей
 */
class Table_recource {
    Recource *recources; ///< Динамический массив ресурсов
    int size; ///< Текущее количество ресурсов
    int capacity; ///< Размер таблицы
    public:

        /**
         * @brief Конструктор по умолчанию
         * @details Инициализирует все поля нулями
         */
        Table_recource();

        /**
         * @brief Полный конструктор
         * @param init_capacity Размер таблицы
         * @param init_size Размер массива, которым будут инициализировать данную таблицу
         * @param init_recources Динамический массив для инициализации
         */
        Table_recource(int init_capacity, int init_size, const Recource *init_recources);

        /**
         * @brief Копирующий конструктор
         * @param other Таблица, с которой будут копироваться данные
         */
        Table_recource(const Table_recource &other);

        /**
         * @brief Перемещающий конструктор
         * @param tab_rec Талица для перемещения
         */
        Table_recource(Table_recource &&tab_rec) noexcept;

        /**
         * @brief Инициализирующий конструктор
         * @param init_capacity Размер таблицы
         * @details только задаёт размер таблицы и выделяет память, остальные значения инициализирует нулями
         */
        Table_recource(int init_capacity);

        /**
         * @brief Деструктор
         */
        ~Table_recource();


        /**
         * @brief Перечисление для статуса заполнения таблицы
         */
        enum class Check_content {
            EMPTY = 0, ///< Таблица пустая
            FULL = 1, ///< Таблица полная
            PARTIAL = 2 ///< Таблица частично заполнена
        };

        /**
         * @brief Получить массив ресурсов (только для чтения)
         * @return Указатель на массив ресурсов
         */
        const Recource * get_recources() const;

        /**
         * @brief Получить размер таблицы
         * @return размер таблицы
         */
        int get_capacity() const;

        /**
         * @brief Получить текущий размер таблицы
         * @return Количество ресурсов в таблице
         */
        int get_size() const;

        /**
         * @brief Получить массив ресурсов для ввода
         * @return Указатель на массив ресурсов
         */
        Recource * get_recources_input();

        /**
         * @brief Установить размер таблицы
         * @param input_size Новый размер
         */
        void set_size(int input_size);

        /**
         * @brief Добавить ресурс в таблицу
         * @param new_rec Новый ресурс
         * @throws std::out_of_range если таблица заполнена
         */
        void operator +=(const Recource &new_rec);

        /**
         * @brief Отсортировать таблицу по наименованию ресурсов
         */
        void sort_arr();

        /**
         * @brief Оператор доступа к ресурсу по наименованию
         * @param target_name Наименование искомого ресурса
         * @return Найденный ресурс
         * @throws std::invalid_argument если ресурс не найден
         */
        const Recource& operator [] (const std::string &target_name);

        /**
         * @brief Проверить заполненность таблицы
         * @return 0 - пустая, 1 - полная, 2 - частично заполнена
         */
        Check_content check_full() const;

        /**
         * @brief Удалить ресурс по наименованию
         * @param target_name Наименование ресурса для удаления
         * @throws std::invalid_argument если ресурс не найден
         */
        void delete_recource(const std::string &target_name);

        /**
         * @brief Рассчитать общую прибыль от всех ресурсов
         * @return Общая прибыль
         */
        int general_profit() const;

        /**
         * @brief Умножить производство и потребление всех ресурсов на коэффициент
         * @param n Множитель
         */
        void operator *(int n);

        /**
         * @brief Переименовать ресурс
         * @param old_name Старое наименование
         * @param new_name Новое наименование
         * @throws std::invalid_argument если ресурс не найден
         */
        void rename_recource(const std::string &old_name, const std::string &new_name);

        /**
         * @brief Оператор присваивания (копирование)
         * @param other_obj Объект для копирования
         * @return Ссылка на текущий объект
         */
        Table_recource &operator =(const Table_recource &other_obj);

        /**
         * @brief Оператор присваивания (перемещение)
         * @param other_obj Объект для перемещения
         * @return Ссылка на текущий объект
         */
        Table_recource &operator =(Table_recource &&other_obj) noexcept;
};

/**
 * @brief Оператор вывода таблицы ресурсов в поток
 * @param os Выходной поток
 * @param tab_rec Таблица для вывода
 * @return Ссылка на выходной поток
 */
std::ostream& operator <<(std::ostream &os, const Table_recource &tab_rec);

/**
 * @brief Оператор ввода таблицы ресурсов из потока
 * @param is Входной поток
 * @param tab_rec Таблица для заполнения
 * @return Ссылка на входной поток
 */
std::istream& operator >>(std::istream &is, Table_recource &tab_rec);
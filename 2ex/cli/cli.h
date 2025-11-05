//
// Created by kairos on 11/5/25.
//

#ifndef INC_2_CLI_H
#define INC_2_CLI_H

#include "../lib/table_recource.h"
#include "../io/io.h"

/**
 * @brief Класс CLI — консольный интерфейс для работы с таблицей ресурсов.
 *
 * Позволяет добавлять, удалять, искать, переименовывать ресурсы и вычислять прибыль.
 */
class CLI {
private:
    /// Таблица ресурсов
    Table_recource table;

    /// Инициализация таблицы при запуске
    void createTable();

    /// Добавление нового ресурса
    void addResource();

    /// Удаление ресурса по имени
    void deleteResource();

    /// Переименование ресурса
    void renameResource();

    /// Поиск и вывод ресурса по имени
    void showResource();

    /// Показ всех ресурсов
    void showAll() const;

    /// Умножение оборота ресурсов
    void multiplyResources();

    /// Подсчёт общей прибыли
    void showProfit() const;

    /// Вывод меню
    static void showMenu();

    /// Очистка буфера ввода (на случай ошибок)
    static void clearInputBuffer();

public:
    /// Конструктор по умолчанию
    CLI() = default;

    /// Запуск CLI-интерфейса
    void run();
};

#endif //INC_2_CLI_H

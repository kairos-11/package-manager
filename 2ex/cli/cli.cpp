//
// Created by kairos on 11/5/25.
//

#include "cli.h"
#include <iostream>

void CLI::clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void CLI::showMenu() {
    std::cout << "\n===== МЕНЮ УПРАВЛЕНИЯ РЕСУРСАМИ =====\n";
    std::cout << "1. Добавить ресурс\n";
    std::cout << "2. Показать все ресурсы\n";
    std::cout << "3. Удалить ресурс\n";
    std::cout << "4. Найти ресурс по имени\n";
    std::cout << "5. Увеличить оборот (×n)\n";
    std::cout << "6. Общая прибыль\n";
    std::cout << "7. Переименовать ресурс\n";
    std::cout << "8. Выход\n";
    std::cout << "Выберите пункт: ";
}

void CLI::createTable() {
    std::cout << "Введите вместимость таблицы ресурсов: ";
    const int capacity = readInt(std::cin);
    table = Table_recource(capacity);
}

void CLI::addResource() {
    if (table.check_full() == Table_recource::Check_content::FULL) {
        std::cout << "❌ Таблица полна.\n";
        return;
    }
    std::cout << "Введите наименование ресурса: ";
    const std::string name = readLine(std::cin);
    std::cout << "Введите потребление (кг/д): ";
    const int cons = readInt(std::cin);
    std::cout << "Введите производство (кг/д): ";
    const int prod = readInt(std::cin);
    std::cout << "Введите цену (у.е./кг): ";
    const int price = readInt(std::cin);

    const Recource rec(name, cons, prod, price);
    try {
        table += rec;
        std::cout << "✅ Ресурс добавлен.\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}

void CLI::deleteResource() {
    std::cout << "Введите имя ресурса для удаления: ";
    const std::string name = readLine(std::cin);
    try {
        table.delete_recource(name);
        std::cout << "✅ Ресурс удалён.\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}

void CLI::renameResource() {
    std::cout << "Введите старое имя ресурса: ";
    const std::string old_name = readLine(std::cin);
    std::cout << "Введите новое имя ресурса: ";
    const std::string new_name = readLine(std::cin);
    try {
        table.rename_recource(old_name, new_name);
        std::cout << "✅ Имя изменено.\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}

void CLI::showResource() {
    std::cout << "Введите имя ресурса: ";
    const std::string name = readLine(std::cin);
    try {
        const Recource& r = table[name];
        std::cout << r;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}

void CLI::showAll() const {
    if (table.get_size() == 0) {
        std::cout << "Таблица пуста.\n";
        return;
    }
    std::cout << table;
}

void CLI::multiplyResources() {
    std::cout << "Введите коэффициент увеличения: ";
    const int k = readInt(std::cin);
    table * k;
    std::cout << "✅ Производство и потребление увеличены.\n";
}

void CLI::showProfit() const {
    const int profit = table.general_profit();
    std::cout << "💰 Общая прибыль (за день): " << profit << " у.е.\n";
}

void CLI::run() {
    std::cout << "=== Менеджер производственных ресурсов ===\n";
    createTable();

    bool running = true;
    while (running) {
        showMenu();

        switch (readInt(std::cin)) {
            case 1: addResource(); break;
            case 2: showAll(); break;
            case 3: deleteResource(); break;
            case 4: showResource(); break;
            case 5: multiplyResources(); break;
            case 6: showProfit(); break;
            case 7: renameResource(); break;
            case 8: running = false; break;
            default:
                std::cout << "Некорректный выбор.\n";
                clearInputBuffer();
        }
    }

    std::cout << "Выход из программы...\n";
}

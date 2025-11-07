#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <compare>
#include <utility>

#include "recource.h"
#include "table_recource.h"

int main() {
    try {
        Recource rec1{"Древесина", 10, 10, 10};
        Recource rec2{"Древеfа", 10, 10, 10};
        Recource rec3{"a", 10, 10, 10};
        Recource rec4{"ai", 20, 20, 10};
        Recource rec5{"b", 20, 20, 100};
        
        Table_recource tab{2};

            Recource rec{"Древесина", 10, 10, 10};

            tab += rec;
            
            std::cout << tab;


    } catch(const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }





    // std::cout << "Наименование: " << rec1.get_name() << std::endl;
    // std::cout << "Потребление: " << rec1.get_consumption() << std::endl;
    // std::cout << "Производство: " << rec1.get_production() << std::endl;
    // std::cout << "Цена: " << rec1.get_production() << " у.е./кг" << std::endl;

    // std::cout << "<1>" << std::endl;
    
    // rec1.set_name("Кирпичи");
    // rec1.set_consumption(40);
    // rec1.set_production(40);
    // rec1.set_price(70);

    // rec1.output_state();

    // std::cout << "<2>" << std::endl;

    // rec1.input_state();

    // rec1.unite_object(rec2);
    // rec1.compare_object(rec2);
    // rec1.profit_week();

    // std::cout << "<3>" << std::endl;

    // rec1.increase_x_production(3);
    // rec1.increase_x_production(3);

    // rec1.output_state();

    return 0;
}
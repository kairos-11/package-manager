#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <catch2/generators/catch_generators_random.hpp> 
#include <catch2/generators/catch_generators_adapters.hpp>

#include <algorithm>

#include "recource.h"
#include "table_recource.h"

TEST_CASE("Recource functional", "Recource") {

    SECTION("Empty constructor") {
        Recource rec{};
        REQUIRE(rec.get_name() == "");
        REQUIRE(rec.get_consumption() == 0);
        REQUIRE(rec.get_production() == 0);
        REQUIRE(rec.get_price() == 0);
    }

    SECTION("Full constructor") {
        Recource rec{"Сено", 10, 10, 10};
        REQUIRE(rec.get_name() == "Сено");
        REQUIRE(rec.get_consumption() == 10);
        REQUIRE(rec.get_production() == 10);
        REQUIRE(rec.get_price() == 10);
    }

    SECTION("Constructor init_name init_price") {
        Recource rec{"Древесина", 20};
        REQUIRE(rec.get_name() == "Древесина");
        REQUIRE(rec.get_consumption() == 0);
        REQUIRE(rec.get_production() == 0);
        REQUIRE(rec.get_price() == 20);
    }

    SECTION("getters and setters") {
        Recource rec{};

        rec.set_name("Вода");
        int a = GENERATE(take(1, random(1, 1000)));
        rec.set_consumption(a);
        int b = GENERATE(take(1, random(1, 1000)));
        rec.set_production(b);
        int c = GENERATE(take(1, random(1, 1000)));
        rec.set_price(c);
        
        REQUIRE(rec.get_name() == "Вода");
        REQUIRE(rec.get_consumption() == a);
        REQUIRE(rec.get_production() == b);
        REQUIRE(rec.get_price() == c);
    }

    SECTION("output state operator <<") {
        int consumption = GENERATE(take(1, random(1, 100)));
        int production = GENERATE(take(1, random(1, 100)));
        int price = GENERATE(take(1, random(1, 100)));
        Recource rec{"Древесина", consumption, production, price};

        std::ostringstream oss;

        oss << rec;

        std::string output = oss.str();

        REQUIRE(output.find("Наименование: Древесина") != std::string::npos);
        REQUIRE(output.find("Потребление: " + std::to_string(consumption) + " кг/д") != std::string::npos);
        REQUIRE(output.find("Производство: " + std::to_string(production) + " кг/д") != std::string::npos);
        REQUIRE(output.find("Цена: " + std::to_string(price) + " у.е./кг") != std::string::npos);
    }

    SECTION("input state operator >>") {
        Recource rec{};
        
        std::istringstream iss("Сено\n20\n20\n5");

        iss >> rec;

        REQUIRE(rec.get_name() == "Сено");
        REQUIRE(rec.get_consumption() == 20);
        REQUIRE(rec.get_production() == 20);
        REQUIRE(rec.get_price() == 5);
    }

    SECTION("unite recources, operator +") {
        Recource rec1{"Древесина", 20, 20, 10};
        Recource rec2{"Древесина", 10, 10, 5};

        Recource rec3 = rec1 + rec2;

        REQUIRE(rec1.get_name() == rec3.get_name());
        REQUIRE(rec3.get_consumption() == rec1.get_consumption() + rec2.get_consumption());
        REQUIRE(rec3.get_production() == rec1.get_production() + rec2.get_production());
        int min_price = (rec1.get_price() > rec2.get_price()) ? rec2.get_price() : rec1.get_price();
        REQUIRE(rec3.get_price() == min_price);

        SECTION("unite recources incorrect") {
            Recource rec1{"Сахар", 20, 20, 10};
            Recource rec2{"Древесина", 10, 10, 5};

            REQUIRE_THROWS(rec1 + rec2);
        }
    }

    SECTION("compare operator <=>") {
        Recource rec1{"aaaaaa", 10, 10, 10};
        Recource rec2{"aaaaaa", 10, 10, 10};
        Recource rec3{"bbbbbb", 20, 20, 10};

        std::strong_ordering result1 = rec1 <=> rec2;
        std::strong_ordering result2 = rec1 <=> rec3;
        std::strong_ordering result3 = rec3 <=> rec1;

        REQUIRE(result1 == std::strong_ordering::equal);
        REQUIRE(result2 == std::strong_ordering::less);
        REQUIRE(result3 == std::strong_ordering::greater);
    }

    SECTION("profit week") {
        Recource rec1{"Древесина", 20, 10, 10};
        Recource rec2{"Сахар", 10, 30, 10};

        REQUIRE(rec1.profit_week() == 700);
        REQUIRE(rec2.profit_week() == 700);

    }

    SECTION("operator *") {
        Recource rec{"Древесина", 10, 10, 10};
        
        int n = GENERATE(take(1, random(1, 100)));

        rec*n;

        REQUIRE(rec.get_consumption() == 10*n);
        REQUIRE(rec.get_production() == 10*n);
    }

    SECTION("operator =") {
        Recource rec{"Древесина", 20, 30, 20};
        Recource rec2{"Сено", 50, 50, 10};

        rec = rec;
        REQUIRE(rec.get_name() == "Древесина");
        REQUIRE(rec.get_consumption() == 20);
        REQUIRE(rec.get_production() == 30);
        REQUIRE(rec.get_price() == 20);

        rec = rec2;

        REQUIRE(rec.get_name() == "Сено");
        REQUIRE(rec.get_consumption() == 50);
        REQUIRE(rec.get_production() == 50);
        REQUIRE(rec.get_price() == 10);
    }

}

TEST_CASE("Table_recource functional", "Table_recource") {

    SECTION("Empty constructor") {
        Table_recource tab{};

        REQUIRE(tab.get_capacity() == 0);
        REQUIRE(tab.get_size() == 0);
        REQUIRE(tab.get_recources() == nullptr);
    }

    SECTION("Constructor with size, capacity, array of recources") {
        Recource rec1{"a", 10, 10, 5};
        Recource rec2{"b", 10, 5, 5};
        Recource *recources = new Recource[2]{rec1, rec2};
        Table_recource tab{5, 2, recources};

        const Recource *tab_recources = tab.get_recources();
        for(int i = 0; i < tab.get_size(); i++) {
            REQUIRE(tab_recources[i].get_name() == recources[i].get_name());
            REQUIRE(tab_recources[i].get_consumption() == recources[i].get_consumption());
            REQUIRE(tab_recources[i].get_production() == recources[i].get_production());
            REQUIRE(tab_recources[i].get_price() == recources[i].get_price());
        }

        REQUIRE(tab.get_capacity() == 5);
        REQUIRE(tab.get_size() == 2);

        delete[] recources;
    }

    SECTION("copy constructor") {
        Recource rec1{"a", 10, 10, 5};
        Recource rec2{"b", 10, 5, 5};
        Recource *recources = new Recource[2]{rec1, rec2};
        Table_recource tab{5, 2, recources};

        Table_recource tab2{tab};

        const Recource *tab_recources = tab2.get_recources();
        for(int i = 0; i < tab.get_size(); i++) {
            REQUIRE(tab_recources[i].get_name() == recources[i].get_name());
            REQUIRE(tab_recources[i].get_consumption() == recources[i].get_consumption());
            REQUIRE(tab_recources[i].get_production() == recources[i].get_production());
            REQUIRE(tab_recources[i].get_price() == recources[i].get_price());
        }

        REQUIRE(tab2.get_capacity() == 5);
        REQUIRE(tab2.get_size() == 2);

        delete[] recources;
    }

    SECTION("Movement constructor") {
        Recource rec1{"a", 10, 10, 5};
        Recource rec2{"b", 10, 5, 5};
        Recource *recources = new Recource[2]{rec1, rec2};
        Table_recource tab{5, 2, recources};

        Table_recource tab2{std::move(tab)};

        const Recource *tab_recources = tab2.get_recources();
        for(int i = 0; i < tab2.get_size(); i++) {
            REQUIRE(tab_recources[i].get_name() == recources[i].get_name());
            REQUIRE(tab_recources[i].get_consumption() == recources[i].get_consumption());
            REQUIRE(tab_recources[i].get_production() == recources[i].get_production());
            REQUIRE(tab_recources[i].get_price() == recources[i].get_price());
        }

        REQUIRE(tab2.get_capacity() == 5);
        REQUIRE(tab2.get_size() == 2);

        REQUIRE(tab.get_recources() == nullptr);
        REQUIRE(tab.get_size() == 0);
        REQUIRE(tab.get_capacity() == 0);

        delete[] recources;
    }

    SECTION("Init constructor") {
        Table_recource tab{5};

        REQUIRE(tab.get_size() == 0);
        REQUIRE(tab.get_capacity() == 5);
        REQUIRE(tab.get_recources() != nullptr);
    }

    SECTION("Destructor") {
        {
            Table_recource tab{0};
        }
        {
            Table_recource tab{5};
        }

        SUCCEED("Destructor is correct");
    }

    SECTION("Getters") {
        Table_recource tab{};

        REQUIRE(tab.get_size() == 0);
        REQUIRE(tab.get_capacity() == 0);
        REQUIRE(tab.get_recources() == nullptr);
    }

    SECTION("get recource input and set size") {
        Table_recource tab{5};

        Recource *recources = tab.get_recources_input();

        std::istringstream is1("Вода\n10\n10\n5");
        std::istringstream is2("Газировка\n20\n20\n10");

        is1 >> recources[0];
        is2 >> recources[1];

        tab.set_size(2);

        REQUIRE(tab.get_recources()[0].get_name() == "Вода");
        REQUIRE(tab.get_recources()[0].get_consumption() == 10);
        REQUIRE(tab.get_recources()[0].get_production() == 10);
        REQUIRE(tab.get_recources()[0].get_price() == 5);

        REQUIRE(tab.get_recources()[1].get_name() == "Газировка");
        REQUIRE(tab.get_recources()[1].get_consumption() == 20);
        REQUIRE(tab.get_recources()[1].get_production() == 20);
        REQUIRE(tab.get_recources()[1].get_price() == 10);

        REQUIRE(tab.get_size() == 2);
    }

    SECTION("operator +=") {
        Table_recource tab{5};
        Recource rec{"Дрова", 10, 10, 5};

        int size_before = tab.get_size();

        tab += rec;
        
        int index = tab.get_size() - 1;
        REQUIRE(tab.get_recources()[index].get_name() == "Дрова");
        REQUIRE(tab.get_recources()[index].get_consumption() == 10);
        REQUIRE(tab.get_recources()[index].get_production() == 10);
        REQUIRE(tab.get_recources()[index].get_price() == 5);
        REQUIRE(tab.get_size() == size_before + 1);

        SECTION("if will throw") {
            Table_recource tab{1};
            tab += rec;
            REQUIRE_THROWS(tab += rec);
        }
    }

    SECTION("sort array") {
        Table_recource tab{5};
        Recource rec1{"c", 10, 10, 10};
        Recource rec2{"a", 10, 10, 10};
        Recource rec3{"b", 10, 10, 10};

        tab += rec1;
        tab += rec2;
        tab += rec3;

        tab.sort_arr();

        REQUIRE(tab.get_recources()[0].get_name() == "a");
        REQUIRE(tab.get_recources()[1].get_name() == "b");
        REQUIRE(tab.get_recources()[2].get_name() == "c");
    }

    SECTION("binary search operator []") {
        Table_recource tab{5};
        Recource rec1{"c", 10, 20, 5};
        Recource rec2{"a", 10, 10, 10};
        Recource rec3{"b", 10, 10, 10};

        tab += rec1;
        tab += rec2;
        tab += rec3;

        Recource rec = tab["c"];

        REQUIRE(rec.get_name() == "c");
        REQUIRE(rec.get_consumption() == 10);
        REQUIRE(rec.get_production() == 20);
        REQUIRE(rec.get_price() == 5);

        SECTION("not find") {
            REQUIRE_THROWS(tab["g"]);
        }

    }

    SECTION("check full") {
        Table_recource tab{2};

        Recource rec1{"c", 10, 20, 5};
        Recource rec2{"a", 10, 10, 10};

        REQUIRE(tab.check_full() == Table_recource::Check_content::EMPTY);
        tab += rec1;
        REQUIRE(tab.check_full() == Table_recource::Check_content::PARTIAL);
        tab += rec2;
        REQUIRE(tab.check_full() == Table_recource::Check_content::FULL);
    }

    SECTION("delete recource") {
        Table_recource tab{5};

        Recource rec1{"c", 10, 20, 5};
        Recource rec2{"a", 10, 10, 10};

        tab += rec1;
        tab += rec2;

        tab.delete_recource("a");

        REQUIRE(tab.get_size() == 1);
        REQUIRE_THROWS(tab["a"]);

        REQUIRE_THROWS(tab.delete_recource("k"));
    }

    SECTION("general profit") {
        Table_recource tab{5};

        Recource rec1{"c", 10, 20, 5};
        Recource rec2{"a", 20, 10, 10};

        tab += rec1;
        tab += rec2;

        REQUIRE(tab.general_profit() == 20);
    }

    SECTION("operator *") {
        Table_recource tab{5};

        Recource rec1{"a", 20, 10, 10};
        Recource rec2{"c", 10, 20, 5};

        tab += rec1;
        tab += rec2;

        int n = 5;
        tab *n;

        REQUIRE(tab.get_recources()[0].get_consumption() == rec1.get_consumption()*n);
        REQUIRE(tab.get_recources()[0].get_production() == rec1.get_production()*n);
        REQUIRE(tab.get_recources()[1].get_consumption() == rec2.get_consumption()*n);
        REQUIRE(tab.get_recources()[1].get_production() == rec2.get_production()*n);
    }

    SECTION("rename recource") {
        Table_recource tab{5};

        Recource rec1{"a", 20, 10, 10};
        Recource rec2{"c", 10, 20, 5};

        tab += rec1;
        tab += rec2;

        tab.rename_recource("a", "Сено");

        REQUIRE(tab["Сено"].get_consumption() == 20);
        REQUIRE(tab["Сено"].get_production() == 10);
        REQUIRE(tab["Сено"].get_price() == 10);

        REQUIRE_THROWS(tab["a"]);

        SECTION("not found old name") {
            REQUIRE_THROWS(tab.rename_recource("h", "Сено"));
        }
    }

    SECTION("operator = copy") {
        Table_recource tab{5};

        Recource rec1{"a", 20, 10, 10};
        Recource rec2{"c", 10, 20, 5};

        tab += rec1;
        tab += rec2;

        Table_recource tab2{};

        tab = tab;
        tab2 = tab;

        REQUIRE(tab2.get_size() == tab.get_size());
        REQUIRE(tab2.get_capacity() == tab.get_capacity());
        for (int i = 0; i < tab.get_size(); i++) {
            REQUIRE(tab2.get_recources()[i].get_name() == tab.get_recources()[i].get_name());
            REQUIRE(tab2.get_recources()[i].get_consumption() == tab.get_recources()[i].get_consumption());
            REQUIRE(tab2.get_recources()[i].get_production() == tab.get_recources()[i].get_production());
            REQUIRE(tab2.get_recources()[i].get_price() == tab.get_recources()[i].get_price());
        }
    }

    SECTION("operator = movement") {
        Table_recource tab{5};

        Recource rec1{"a", 20, 10, 10};
        Recource rec2{"c", 10, 20, 5};

        tab += rec1;
        tab += rec2;

        Table_recource tab2{};

        tab = std::move(tab);
        tab2 = std::move(tab);

        REQUIRE(tab2.get_size() == 2);
        REQUIRE(tab2.get_capacity() == 5);
        
        REQUIRE(tab2.get_recources()[0].get_name() == "a");
        REQUIRE(tab2.get_recources()[0].get_consumption() == 20);
        REQUIRE(tab2.get_recources()[0].get_production() == 10);
        REQUIRE(tab2.get_recources()[0].get_price() == 10);

        REQUIRE(tab2.get_recources()[1].get_name() == "c");
        REQUIRE(tab2.get_recources()[1].get_consumption() == 10);
        REQUIRE(tab2.get_recources()[1].get_production() == 20);
        REQUIRE(tab2.get_recources()[1].get_price() == 5);

        REQUIRE(tab.get_recources() == nullptr);
        REQUIRE(tab.get_size() == 0);
        REQUIRE(tab.get_capacity() == 0);
    }

    SECTION("operator <<") {
        SECTION("empty table") {
            Table_recource tab{};

            std::ostringstream oss;

            oss << tab;

            std::string output = oss.str();

            REQUIRE(output == "");
        }

        SECTION("table one element") {
            Table_recource tab{2};

            Recource rec{"Древесина", 10, 10, 10};

            tab += rec;

            std::ostringstream oss;
            
            oss << tab;

            std::string output = oss.str();

            REQUIRE(output.find("////////") != std::string::npos);
            REQUIRE(output.find("Наименование: Древесина") != std::string::npos);
            REQUIRE(output.find("Потребление: 10 кг/д") != std::string::npos);
            REQUIRE(output.find("Производство: 10 кг/д") != std::string::npos);
            REQUIRE(output.find("Цена: 10 у.е./кг") != std::string::npos);
        }

        SECTION("table contains 2 or more elements") {
            Table_recource tab{2};

            Recource rec{"Древесина", 10, 10, 10};
            Recource rec2{"Дуб", 10, 10, 10};

            tab += rec;
            tab += rec2;

            std::ostringstream oss;
            
            oss << tab;

            std::string output = oss.str();

            REQUIRE(output.find("Древесина") != std::string::npos);
            REQUIRE(output.find("Дуб") != std::string::npos);
        }
    }

    SECTION("operatro >>") {
        SECTION("one element") {
            Table_recource tab{1};

            std::istringstream iss("1\nДревесина\n10\n20\n5");

            iss >> tab;

            REQUIRE(tab.get_size() == 1);

            REQUIRE(tab.get_recources()[0].get_name() == "Древесина");
            REQUIRE(tab.get_recources()[0].get_consumption() == 10);
            REQUIRE(tab.get_recources()[0].get_production() == 20);
            REQUIRE(tab.get_recources()[0].get_price() == 5);

        }

        SECTION("size > capacity") {
            Table_recource tab{3};

            std::istringstream iss("5\nДревесина\n10\n20\n5");

            REQUIRE_THROWS(iss >> tab);
        }

        SECTION("two or more elements") {
            Table_recource tab{3};

            std::istringstream iss("2\nДревесина\n10\n20\n5\nСено\n10\n20\n5");

            iss >> tab;

            REQUIRE(tab.get_size() == 2);

            REQUIRE(tab.get_recources()[0].get_name() == "Древесина");
            REQUIRE(tab.get_recources()[1].get_name() == "Сено");
        }
    }

}
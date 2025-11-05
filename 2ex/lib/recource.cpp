#include <iostream>
#include <string>
#include <compare>

#include "recource.h"

Recource::Recource():
    name(""),
    consumption(0),
    production(0),
    price(0) {}


Recource::Recource(std::string name_init, int consumption_init, int production_init, int price_init):
    name(name_init),
    consumption(consumption_init),
    production(production_init),
    price(price_init) {}

Recource::Recource(std::string name_init, int price_init):
    name(name_init),
    price(price_init),
    consumption(0),
    production(0) {}

std::string Recource::get_name() const {
    return name;
}

int Recource::get_consumption() const {
    return consumption;
}

int Recource::get_production() const {
    return production;
}

int Recource::get_price() const {
    return price;
}

void Recource::set_name(const std::string new_name) {
    name = new_name;
}

void Recource::set_consumption(const int new_consumption) {
    consumption = new_consumption;
}

void Recource::set_production(const int new_production) {
    production = new_production;
}

void Recource::set_price(const int new_price) {
    price = new_price;
}

std::ostream& operator <<(std::ostream &os, const Recource &rec){
    os << "Наименование: " << rec.get_name() << std::endl;
    os << "Потребление: " << rec.get_consumption() << " кг/д" << std::endl;
    os << "Производство: " << rec.get_production() << " кг/д" << std::endl;
    os << "Цена: " << rec.get_price() << " у.е./кг" << std::endl;
    return os;
}

std::istream& operator >> (std::istream &is, Recource &rec) {
    std::string name;
    is >> name;
    rec.set_name(name);
    int consumption;
    is >> consumption;
    rec.set_consumption(consumption);
    int production;
    is >> production;
    rec.set_production(production);
    int price;
    is >> price;
    rec.set_price(price);
    return is;
}

Recource Recource::operator+(const Recource &rec2) {
    if (this->get_name() != rec2.get_name()) {
        throw std::invalid_argument("Даные ресурсы разные");
    }
    int production = this->get_production() + rec2.get_production();
    int consumption = this->get_consumption() + rec2.get_consumption();
    int price = (rec2.get_price() < this->get_price()) ? rec2.get_price() : this->get_price();
    return Recource{this->get_name(), consumption, production, price};
}

std::strong_ordering Recource::operator <=>(const Recource &obj) const{
    return name <=> obj.get_name();
}

int Recource::profit_week() const {
    int profit_week_money;
    if (production > consumption) {
        profit_week_money = consumption*7*price;
    } else {
        profit_week_money = production*7*price;
    }

    return profit_week_money;
}

void Recource::operator *(int n) {
    production = production*n;
    consumption = consumption*n;
}

const Recource & Recource::operator=(const Recource &other_rec) {
    if (this == &other_rec) {
        return *this;
    }

    name = other_rec.get_name();
    consumption = other_rec.get_consumption();
    production = other_rec.get_production();
    price = other_rec.get_price();

    return *this;
}
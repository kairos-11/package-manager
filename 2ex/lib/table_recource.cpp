#include "recource.h"
#include "table_recource.h"

#include <algorithm>
#include <iostream>
#include <vector>
#include <stdexcept>

void Table_recource::sort_arr() {
    std::sort(recources, recources + size, [](const Recource &a, const Recource &b) {
        return a.get_name() < b.get_name();
    });
}

Table_recource::Table_recource(int init_capacity, int init_size, const Recource *init_recources):
    capacity(init_capacity),
    size(init_size) {
        recources = new Recource[capacity];
        std::copy(init_recources, init_recources + std::min(size, capacity), recources);
        sort_arr();
    }

Table_recource::Table_recource(const Table_recource &other):
    capacity(other.capacity),
    size(other.size),
    recources(nullptr) {
        if (capacity) {
            recources = new Recource[capacity];
            std::copy(other.recources, other.recources + other.size, recources);
        }
    }


Table_recource::Table_recource(Table_recource &&tab_rec) noexcept:
    capacity(tab_rec.capacity),
    size(tab_rec.size),
    recources(tab_rec.recources) {
        tab_rec.capacity = 0;
        tab_rec.size = 0;
        tab_rec.recources = nullptr;
    }


Table_recource::Table_recource():
    recources(nullptr),
    capacity(0),
    size(0) {}

Table_recource::Table_recource(int init_capacity):
    size(0),
    capacity(init_capacity) {
        recources = new Recource[init_capacity];
    }

Table_recource::~Table_recource() {
    if (recources != nullptr) {
        delete[] recources;
        recources = nullptr;
    }
    capacity = 0;
    size = 0;
}

const Recource * Table_recource::get_recources() const {
    return recources;
}

int Table_recource::get_capacity() const {
    return capacity;
}

int Table_recource::get_size() const{
    return size;
}

Recource * Table_recource::get_recources_input() {
    return recources;
}

void Table_recource::set_size(int init_size) {
    size = init_size;
}

void Table_recource:: operator +=(const Recource &new_rec) {
    if (size >= capacity) {
        throw std::out_of_range("Таблица заполнена, невозможно добавить новый элемент");
    }

    recources[size] = new_rec;
    size++;
    sort_arr();
}

std::ostream & operator << (std::ostream &os, const Table_recource &tab_rec) {
    const Recource *recources = tab_rec.get_recources();
    int size = tab_rec.get_size();

    std::for_each(recources, recources + size, [&os](const Recource &recource) {
        os << "////////" << std::endl;
        os << recource;
    });
    return os;
}

const Recource & Table_recource::operator [](const std::string &target_name) {
    auto it = std::lower_bound(recources, recources + size, target_name,
        [](const Recource &recource, const std::string &name) {
            return recource.get_name() < name;
        }
    );
    if (it != (recources + size) && it->get_name() == target_name) {
        return *it;
    } else {
        throw std::invalid_argument("Элемент не был найден");
    }
}

Table_recource::Check_content Table_recource::check_full() const {
    if (size == 0) {
        return Check_content::EMPTY;
    } else if (size < capacity) {
        return Check_content::PARTIAL;
    } else {
        return Check_content::FULL;
    }
}

void Table_recource::delete_recource(const std::string &target_name) {
    Recource* it = std::lower_bound(recources, recources + size, target_name,
        [](const Recource &recource, const std::string &name) {
            return recource.get_name() < name;
        }
    );

    if (it != (recources + size) && it->get_name() == target_name) {
        std::copy(it + 1, recources + size, it);
        size--;
    } else {
        throw std::invalid_argument("Элемент не был найден");
    }
}

int Table_recource::general_profit() const{
    int gen_profit = 0;
    std::for_each(recources, recources + size, [&gen_profit](const Recource &recource) {
        if (recource.get_production() > recource.get_consumption()) {
            gen_profit += recource.get_consumption();
        } else {
            gen_profit += recource.get_production();
        }
    });
    return gen_profit;
}

void Table_recource::operator *(int n) {
    std::for_each(recources, recources + size, [&n](Recource &recource) {
        recource.set_production(recource.get_production()*n);
        recource.set_consumption(recource.get_consumption()*n);
    });
}

void Table_recource::rename_recource(const std::string &old_name, const std::string &new_name) {
    auto it = std::lower_bound(recources, recources + size, old_name,
        [](const Recource &recource, const std::string &name) {
            return recource.get_name() < name;
        }
    );
    if (it != (recources + size) && it->get_name() == old_name) {
        it->set_name(new_name);
        sort_arr();
    } else {
        throw std::invalid_argument("Элемент не был найден");
    }
}

std::istream & operator >> (std::istream &is, Table_recource &tab_rec) {
    int n(0);
    is >> n;
    if (n > tab_rec.get_capacity()) {
        throw std::invalid_argument("Переменная size больше capacity");
    }

    std::for_each_n(tab_rec.get_recources_input(), n, [&is](Recource &rec) {
        is >> rec;
    });
    tab_rec.set_size(n);
    tab_rec.sort_arr();
    return is;
}

Table_recource & Table_recource::operator =(const Table_recource &other_obj) {
    if (this == &other_obj) {
        return *this;
    }

    delete[] recources;

    capacity = other_obj.get_capacity();
    size = other_obj.get_size();
    recources = new Recource[capacity];
    std::copy(other_obj.get_recources(), other_obj.get_recources() + other_obj.get_size(), recources);

    return *this;
}

Table_recource & Table_recource::operator =(Table_recource &&other_obj) noexcept{
    if (this == &other_obj) {
        return *this;
    }
    delete[] recources;
    size = other_obj.size;
    capacity = other_obj.capacity;
    recources = other_obj.recources;
    
    other_obj.recources = nullptr;
    other_obj.size = 0;
    other_obj.capacity = 0;

    return *this;
}
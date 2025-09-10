//
// Created by kairos on 9/6/25.
//
#include <iostream>
#include <algorithm>
#include "menu.h"
#include "../student/student.h"

void show_menu() {
    std::cout << "\n=== Menu ===\n";
    std::cout << "1. Add student via console\n";
    std::cout << "2. Add student via Java Properties string\n";
    std::cout << "3. Make a Java Properties string from student\n";
    std::cout << "4. List all students\n";
    std::cout << "5. Exit\n";
    std::cout << "Выберите опцию: ";
}

void find_student(const std::unordered_map<ns::student, ns::student>& students, const std::string& note_name) {
    const ns::student key{note_name};
    if (const auto it = students.find(key); it != students.end()) {
        std::cout << it->second.to_java_props();
    } else {
        std::cout << "nf" << std::endl;
    }
}

void show_all_students(const std::unordered_map<ns::student, ns::student>& students) {
    std::for_each(students.begin(), students.end(), [](const auto& pair) {
        std::cout << '\n';
        pair.second.printData();
    });
}

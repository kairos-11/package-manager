//
// Created by kairos on 9/6/25.
//

#ifndef INC_1_MENU_H
#define INC_1_MENU_H

#include <unordered_map>
#include <string>
#include "../student/student.h"

void show_menu();

void add_student(std::unordered_map<ns::student, ns::student>& students) ;

void find_student(const std::unordered_map<ns::student, ns::student>& students, const std::string& note_name);

void show_all_students(const std::unordered_map<ns::student, ns::student>& students);

template<typename shrek>
void add_student(std::unordered_map<ns::student, ns::student>& students, shrek creator_func) {
    const ns::student student = creator_func();
    if (const auto it = students.find(student); it != students.end())
    {
        throw std::invalid_argument("Student already exists");
    } else if (student.note_name.empty()) {
        throw std::invalid_argument("Student name is empty");
    }
    students[student] = student;
}

#endif //INC_1_MENU_H
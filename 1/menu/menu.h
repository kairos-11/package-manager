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
    ns::student student = creator_func();
    students[student] = student;
}

#endif //INC_1_MENU_H
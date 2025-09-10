//
// Created by kairos on 9/6/25.
//
#include <iostream>
#include <unordered_map>

#include "menu/menu.h"
#include "student/student.h"
#include "io/io.h"



int main() {
    std::unordered_map<ns::student, ns::student> students;
    while (true) {
        show_menu();
        try
        {
            switch (int choice = readVal<int>(std::cin))
            {
                case 1: {
                        add_student(students, [](){
                            return ns::student::input_from_console();
                        });
                        break;
                }
                case 2: {
                        std::cout << "Enter Java Properties string: ";
                        std::string props = readLine(std::cin);

                        add_student(students, [&props]() {
                            return ns::student::input_from_java_props(props);
                        });

                        break;
                }
                case 3: {
                        std::cout << "Note name: ";
                        std::string note_name = readLine(std::cin);
                        find_student(students, note_name);
                        break;
                }
                case 4: {
                        show_all_students(students);
                        break;
                }
                case 5: {
                        return 0;
                }
                default: {
                        std::cout << "Invalid choice." << std::endl;
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        } catch (const std::exception& e){
            std::cerr << e.what() << std::endl;
            if (std::string(e.what()) == "eof.")
            {
                return 0;
            }
            std::cout << "try again.\n" << std::endl;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }

}
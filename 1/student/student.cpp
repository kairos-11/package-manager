//
// Created by kairos on 9/6/25.
//
#include <iostream>
#include <format>
#include <sstream>
#include <iterator>
#include <algorithm>

#include "student.h"
#include "../io/io.h"


namespace ns {
    void student::printData() const {
        std::cout << "note name: " << this->note_name << '\n'
                  << "name: " << this->name << '\n'
                  << "group: " << this->group << '\n'
                  << "grade: " << this->grade << std::endl;
    }

    student student::input_from_console() {
        student student;
        std::cout << "\nnote name: ";
        student.note_name = readLine(std::cin);

        std::cout << "name: ";
        student.name = readLine(std::cin);

        std::cout << "group: ";
        student.group = readLine(std::cin);

        std::cout << "grade: ";
        student.grade = readVal<double>(std::cin);

        return student;
    }

    std::string student::to_java_props() const {
        return std::format("\n{0}.name={1}\n{0}.group={2}\n{0}.grade={3:.2f}\n",
            this->note_name, this->name,
            this->group, static_cast<double>(this->grade));
    }

    const char* student::to_java_props(const char*) const {
        std::string result = to_java_props();

        if (result.empty()) {
            return "\0";
        }
        char* str = new char[result.size() + 1];
        std::copy(result.begin(), result.end(), str);
        str[result.size()] = '\0';
        return str;
    }

    std::pair<const char*, size_t> student::to_java_props(const char*, size_t) const {
        std::string result = to_java_props();
        if (result.empty()) {
            return std::make_pair("\0", 0);
        }
        char* str = new char[result.size() + 1];
        std::copy(result.begin(), result.end(), str);
        str[result.size()] = '\0';
        return std::make_pair(str, result.size());
    }

    //student.name=KSA student.group=Б23-123 student.grade=4.6

    student student::input_from_java_props(const std::string &str) {
        student result;
        std::stringstream ss(str);

        try {
            std::for_each(std::istream_iterator<std::string>(ss),
                         std::istream_iterator<std::string>(),
                         [&result](const std::string& line) {
                const size_t dot = line.find('.');
                const size_t eq = line.find('=');

                if (dot == std::string::npos || eq == std::string::npos) {
                    throw std::invalid_argument("Invalid input " + line);
                }

                const std::string key = line.substr(dot + 1, eq - dot - 1);
                const std::string value = line.substr(eq + 1);

                if (key == "name") {
                    result.name = value;
                    result.note_name = line.substr(0, dot);

                } else if (key == "group") {
                    result.group = value;
                } else if (key == "grade") {
                    result.grade = std::stod(value);
                } else {
                    throw std::invalid_argument("Invalid key " + key);
                }
            });
        } catch (const std::exception &e) {
            throw std::runtime_error("Error while parsing: " + std::string(e.what()));
        }

        return result;
    }

    student student::input_from_java_props(const char* str) {
        if (str == nullptr) {
            throw std::invalid_argument("Invalid input");
        }
        return input_from_java_props(std::string(str));
    }

    student student::input_from_java_props(const char* str, size_t len) {
        if (str == nullptr || len == 0) {
            throw std::invalid_argument("Invalid input");
        }

        const std::string new_str(str, len);
        return input_from_java_props(new_str);
    }

    bool student::operator==(const student& other) const {
        return this->note_name == other.note_name;
    }
}

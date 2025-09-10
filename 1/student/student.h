//
// Created by kairos on 9/6/25.
//

#ifndef INC_1_STUDENT_H
#define INC_1_STUDENT_H

namespace ns {
    struct student {
        std::string note_name;
        std::string name;
        std::string group;
        double grade{};

        student() = default;

        explicit student(std::string note, std::string n="", std::string g="", double gr = 0.0)
            : note_name(std::move(note)), name(std::move(n)), group(std::move(g)), grade(gr) {}

        void printData() const;

        static student input_from_console();

        std::string to_java_props() const;
        const char* to_java_props(const char*) const;
        std::pair<const char*, size_t> to_java_props(const char*, size_t) const;

        static student input_from_java_props(const std::string& str);
        static student input_from_java_props(const char* str);
        static student input_from_java_props(const char* buf, size_t len);

        bool operator==(const student& other) const;
    };
}

template<>
struct std::hash<ns::student> {
    size_t operator()(const ns::student& student) const noexcept {
        return hash<string>()(student.note_name);
    }
};


#endif //INC_1_STUDENT_H
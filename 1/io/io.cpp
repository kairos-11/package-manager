//
// Created by kairos on 9/6/25.
//

#include "io.h"
#include <string>
#include <limits>

void process_error(std::istream &is) {
    if (is.bad()) {
        throw std::runtime_error("Very bad.");
    }
    if (is.eof()) {
        throw std::runtime_error("eof.");
    }
    if (is.fail()) {
        is.clear();
        std::cerr << "Invalid input. Try again: ";
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int readint(std::istream& is) {
    int res;
    is >> res;

    while (!is.good()) {
        process_error(is);
        is >> res;
    }

    return res;
}

double readdouble(std::istream& is) {
    double res;
    is >> res;

    while (!is.good()) {
        process_error(is);
        is >> res;
    }

    return res;
}

std::string readline(std::istream& is) {
    std::string res;
    std::getline(is, res);

    while (!is.good()) {
        process_error(is);
        std::getline(is, res);
    }

    return res;
}

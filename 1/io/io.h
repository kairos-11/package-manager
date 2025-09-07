//
// Created by kairos on 9/6/25.
//

#ifndef INC_1_IO_H
#define INC_1_IO_H

#include <iostream>
#include <limits>

std::string readline(std::istream& is);

int readint(std::istream& in);

double readdouble(std::istream& in);

void process_error(std::istream& is);

template <typename amogus>
amogus readval(std::istream& is) {
    amogus res;
    is >> res;

    while (!is.good()) {
        process_error(is);
        is >> res;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return res;
}

#endif //INC_1_IO_H
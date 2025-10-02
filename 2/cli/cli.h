//
// Created by kairos on 10/2/25.
//

#ifndef INC_2_CLI_H
#define INC_2_CLI_H

#include <vector>
#include "../lib/Container.h"


class CLI {
private:
    std::vector<Container> containers;


    static void clearInputBuffer();

    static void pause();

    static void showMenu();
    void createContainer();
    void showAll();
    void inputContainer();
    void reload();
    void addWeight();
    void showInfo();

public:
    CLI() = default;
    void run();
};

#endif //INC_2_CLI_H
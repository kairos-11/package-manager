#ifndef INC_2_CLI_H
#define INC_2_CLI_H

#include "../lib/Train/Train.h"

class CLI {
private:
    Train train;

    static void clearInputBuffer();
    static void showMenu();

    void createTrain();
    void addContainer();
    void removeContainer();
    void showAll() const;
    void showContainerInfo();
    void addWeight();
    void reload();
    void minimizeTrain();
    void ensureSafety();

public:
    CLI() = default;
    void run();
};

#endif //INC_2_CLI_H

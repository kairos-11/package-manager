#include "cli.h"
#include "../io/io.h"
#include <iostream>
#include <limits>

using namespace std;

void CLI::clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void CLI::showMenu() {
    cout << "\n==== TRAIN MENU ====\n";
    cout << "1. Create train\n";
    cout << "2. Add container to train\n";
    cout << "3. Remove container from train\n";
    cout << "4. Show all containers\n";
    cout << "5. Show info about a container\n";
    cout << "6. Add weight to container\n";
    cout << "7. Reload cargo between containers\n";
    cout << "8. Minimize train\n";
    cout << "9. Ensure safety (hazardous separation)\n";
    cout << "10. Exit\n";
    cout << "Choose option: ";
}

void CLI::createTrain() {
    cout << "\n--- Train creation ---\n";
    cout << "Enter max train weight: ";
    const double maxW = readDouble(cin);
    cout << "Enter max cargo volume per container: ";
    const double maxV = readDouble(cin);

    try {
        train = Train(maxW, maxV);
        cout << "Train created successfully!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::addContainer() {
    cout << "\n--- Add container ---\n";
    cout << "Enter cargo name: ";
    string name; getline(cin, name);

    cout << "Enter weight: ";
    const double w = readDouble(cin);
    cout << "Enter volume: ";
    const double v = readDouble(cin);
    cout << "Enter max volume: ";
    const double mv = readDouble(cin);
    cout << "Choose category (0-Empty, 1-Pieces, 2-Bulk, 3-Liquids, 4-Gases, 5-Hazardous): ";
    int cat = readInt(cin);

    try {
        const Container c(name, w, v, mv, static_cast<CargoCategory>(cat));
        train += c;
        cout << "Container added!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::removeContainer() {
    showAll();
    cout << "Enter container index to remove: ";
    const int idx = readInt(cin);

    try {
        train.remove(idx);
        cout << "Container removed!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::showAll() const {
    cout << "\n--- Train contents ---\n";
    cout << train << endl;
}

void CLI::showContainerInfo() {
    cout << "\n--- Container info ---\n";
    showAll();
    cout << "Enter container index: ";
    const int idx = readInt(cin);

    try {
        train[idx].print(cout) << endl;
        cout << "Density: " << train[idx].getDensity() << endl;
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::addWeight() {
    showAll();
    cout << "Choose container index: ";
    const int i = readInt(cin);
    cout << "Enter weight to add: ";
    const double w = readDouble(cin);

    try {
        train[i].addWeight(w);
        cout << "Weight added!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::reload() {
    showAll();
    cout << "Source container index: ";
    const int from = readInt(cin);
    cout << "Destination container index: ";
    const int to = readInt(cin);
    cout << "Weight to reload: ";
    const double w = readDouble(cin);

    try {
        train[from].reloadWeight(train[to], w);
        cout << "Reload successful!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::minimizeTrain() {
    try {
        train.minimizeTrain();
        cout << "Train minimized (merged similar cargos)!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::ensureSafety() {
    try {
        train.ensureSafety();
        cout << "Train rearranged safely!\n";
    } catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void CLI::run() {
    while (true) {
        showMenu();
        switch (readInt(cin)) {
            case 1: createTrain(); break;
            case 2: addContainer(); break;
            case 3: removeContainer(); break;
            case 4: showAll(); break;
            case 5: showContainerInfo(); break;
            case 6: addWeight(); break;
            case 7: reload(); break;
            case 8: minimizeTrain(); break;
            case 9: ensureSafety(); break;
            case 10: cout << "Exiting...\n"; return;
            default: cout << "Invalid input!\n"; break;
        }
    }
}

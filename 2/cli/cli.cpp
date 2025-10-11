#include "cli.h"
#include "../io/io.h"
#include "../lib/Container.h"
#include <iostream>
#include <limits>

using namespace std;

void CLI::clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void CLI::showMenu() {
    cout << "\n==== MENU ====" << endl;
    cout << "1. create new container" << endl;
    cout << "2. list all containers" << endl;
    cout << "3. input manually with istream" << endl;
    cout << "4. reload from one container to another" << endl;
    cout << "5. add weight to container" << endl;
    cout << "6. show info" << endl;
    cout << "7. exit" << endl;
    cout << "choose option: ";
}

void CLI::createContainer() {
    cout << "\n--- creation of new container ---" << endl;
    cout << "enter cargos name: ";
    string name; getline(cin, name);

    cout << "enter weight: ";
    const double weight = readDouble(cin);
    cout << "enter volume: ";
    const double volume = readDouble(cin);
    cout << "enter max volume: ";
    const double maxVolume = readDouble(cin);
    cout << "choose cargos category (0-Empty, 1-Pieces, 2-Bulk, 3-Liquids, 4-Gases, 5-Hazardous): ";
    const int categoryInt = readInt(cin);

    try {
        const Container c(name, weight, volume, maxVolume, static_cast<CargoCategory>(categoryInt));
        containers.push_back(c);
        cout << "Container created!" << endl;
    } catch (const exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

void CLI::showAll() {
    cout << "\n--- Containors list ---" << endl;
    if (containers.empty()) {
        cout << "no containors." << endl;
        return;
    }
    for (size_t i = 0; i < containers.size(); i++) {
        cout << i << ") ";
        containers[i].print(cout) << endl;
    }
}

void CLI::inputContainer() {
    cout << "\nEnter container (name weigt volume max_volume category):" << endl;
    if (Container c; cin >> c) {
        containers.push_back(c);
        cout << "container created!" << endl;
    } else {
        cout << "input error!" << endl;
        clearInputBuffer();
    }
}

void CLI::reload() {
    if (containers.size() < 2) {
        cout << "need atleast 2 containers!" << endl;
        return;
    }
    showAll();
    cout << "source: "; int i1; cin >> i1; clearInputBuffer();
    cout << "dest: "; int i2; cin >> i2; clearInputBuffer();
    cout << "weight for reloading: "; double w; cin >> w; clearInputBuffer();

    try {
        containers[i1].reloadWeight(containers[i2], w);
        cout << "success!" << endl;
    } catch (const exception &e) {
        cout << "error: " << e.what() << endl;
    }
}

void CLI::addWeight() {
    showAll();
    cout << "choose container: "; int i; cin >> i; clearInputBuffer();
    cout << "add weight: "; double w; cin >> w; clearInputBuffer();

    try {
        containers[i].addWeight(w);
        cout << "weight added!" << endl;
    } catch (const exception &e) {
        cout << "error: " << e.what() << endl;
    }
}

void CLI::showInfo() {
    showAll();
    cout << "choose container: "; int i; cin >> i; clearInputBuffer();
    cout << "\n--- info ---" << endl;
    containers[i].print(cout) << endl;
    cout << "density: " << containers[i].getDensity() << endl;
}

void CLI::run() {
    while (true) {
        showMenu();
        switch (int choice = readInt(std::cin)) {
            case 1: createContainer(); break;
            case 2: showAll(); break;
            case 3: inputContainer(); break;
            case 4: reload(); break;
            case 5: addWeight(); break;
            case 6: showInfo(); break;
            case 7: cout << "exiting..." << endl; return;
            default: cout << "wrong input!" << endl;
        }

    }
}

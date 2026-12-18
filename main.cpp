
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Player.h"
#include "Building.h"

using namespace std;

int main() {
    Player player;

    int treeFarmCost = 10;
    int treeFarmProduction = 1;
    int sawmillCost = 50;
    int sawmillProduction = 3;

    ifstream configFile("config.txt");

    if (configFile.is_open()) {
        string line;

        while (getline(configFile, line)) {
            string setting;
            int value;
            string extra;
            istringstream row(line);

            if (!(row >> setting >> value) || (row >> extra)) {
                continue;
            }

            if (value <= 0) {
                continue;
            }

            if (setting == "treeFarmCost") {
                treeFarmCost = value;
            }
            else if (setting == "treeFarmProduction") {
                treeFarmProduction = value;
            }
            else if (setting == "sawmillCost") {
                sawmillCost = value;
            }
            else if (setting == "sawmillProduction") {
                sawmillProduction = value;
            }
        }

        configFile.close();
    }

    Building treeFarm(treeFarmCost, treeFarmProduction);
    Building sawmill(sawmillCost, sawmillProduction);

    ifstream saveFile("save.txt");

    if (saveFile.is_open()) {
        string line;

        while (getline(saveFile, line)) {
            string setting;
            int value;
            string extra;
            istringstream row(line);

            if (!(row >> setting >> value) || (row >> extra)) {
                continue;
            }

            if (value < 0) {
                continue;
            }

            if (setting == "wood") {
                player.setWood(value);
            }
            else if (setting == "treeFarm") {
                treeFarm.setAmount(value);
            }
            else if (setting == "sawmill") {
                sawmill.setAmount(value);
            }
        }

        saveFile.close();
        cout << "Speles progress ir ieladets!" << endl;
    }
    else {
        cout << "Sak jaunu speli!" << endl;
    }

    int choice;

    cout << "\n KOKU VĀKŠANA " << endl;

    do {
        int woodPerClick = 1
            + treeFarm.getAmount() * treeFarm.getProduction()
            + sawmill.getAmount() * sawmill.getProduction();

        cout << "\nTava koksne: " << player.getWood() << endl;
        cout << "Koku audzetavas: " << treeFarm.getAmount() << endl;
        cout << "Kokzagetavas: " << sawmill.getAmount() << endl;

        cout << "\n1. Savakt koksni (+" << woodPerClick << ")" << endl;
        cout << "2. Nopirkt koku audzetavu (" << treeFarmCost << " koksnes)" << endl;
        cout << "3. Nopirkt kokzagetavu (" << sawmillCost << " koksnes)" << endl;
        cout << "0. Iziet no speles" << endl;

        cout << "Tava izvele: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ludzu, ievadi ciparu!" << endl;
            continue;
        }

        if (choice == 1) {
            for (int i = 0; i < woodPerClick; i++) {
                player.collectWood();
            }

            cout << "Tu savaci " << woodPerClick << " koksnes!" << endl;
        }
        else if (choice == 2) {
            if (treeFarm.buy(player)) {
                cout << "Tu nopirki koku audzetavu!" << endl;
            }
            else {
                cout << "Nepietiek koksnes!" << endl;
            }
        }
        else if (choice == 3) {
            if (sawmill.buy(player)) {
                cout << "Tu nopirki kokzagetavu!" << endl;
            }
            else {
                cout << "Nepietiek koksnes!" << endl;
            }
        }
        else if (choice == 0) {
            cout << "Paldies par speli!" << endl;
        }
        else {
            cout << "Nepareiza izvele!" << endl;
        }

    } while (choice != 0);

    ofstream outputFile("save.txt");

    if (outputFile.is_open()) {
        outputFile << "wood " << player.getWood() << endl;
        outputFile << "treeFarm " << treeFarm.getAmount() << endl;
        outputFile << "sawmill " << sawmill.getAmount() << endl;

        outputFile.close();

        cout << "Speles progress ir saglabats!" << endl;
    }
    else {
        cout << "Kluda: neizdevas saglabat speli!" << endl;
    }

    return 0;
}

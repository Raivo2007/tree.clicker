#include "Building.h"

Building::Building(int buildingCost, int buildingProduction) {
    cost = buildingCost;
    production = buildingProduction;
    amount = 0;
}

bool Building::buy(Player& player) {
    if (player.spendWood(cost)) {
        amount = amount + 1;
        return true;
    }

    return false;
}

int Building::getAmount() const {
    return amount;
}

int Building::getProduction() const {
    return production;
}

void Building::setAmount(int newAmount) {
    if (newAmount >= 0) {
        amount = newAmount;
    }
}

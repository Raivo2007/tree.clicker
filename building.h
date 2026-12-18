
#ifndef BUILDING_H
#define BUILDING_H

#include "Player.h"

class Building {
private:
    int cost;
    int production;
    int amount;

public:
    Building(int buildingCost, int buildingProduction);

    bool buy(Player& player);
    int getAmount() const;
    int getProduction() const;
    void setAmount(int newAmount);
};

#endif

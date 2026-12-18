#ifndef PLAYER_H
#define PLAYER_H

class Player {
private:
    int wood;

public:
    Player();

    void collectWood();
    int getWood() const;
    bool spendWood(int amount);
    void setWood(int amount);
};

#endif
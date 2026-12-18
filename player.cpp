
#include "Player.h"

Player::Player() {
    wood = 0;
}

void Player::collectWood() {
    wood = wood + 1;
}

int Player::getWood() const {
    return wood;
}

bool Player::spendWood(int amount) {
    if (amount <= 0 || wood < amount) {
        return false;
    }

    wood = wood - amount;
    return true;
}

void Player::setWood(int amount) {
    if (amount >= 0) {
        wood = amount;
    }
}

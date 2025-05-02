#include "player.h"
#include <algorithm>

Player::Player(int id)
  : id_(id), color_(id), money_(0)
{}

Player::Player(int id, int color, int startingMoney)
  : id_(id), color_(color), money_(startingMoney)
{}

Player::~Player() = default;

int Player::getId() const { return id_; }
int Player::getColor() const { return color_; }
int Player::getMoney() const { return money_; }

int Player::setMoney(int money) {
    if (money < 0) {
        money_ = 0;
    } else {
        money_ = std::min(money, 99999);
    }
    return money_;
}

void Player::getPaid(int amount){
  money_ += amount;
}

void Player::buyUnit(int amount){
  money_ -= amount;
}

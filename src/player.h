#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include <memory>
#include "entity.h"

class Player : public std::enable_shared_from_this<Player> {
public:
    Player(int id, int color, int startingMoney);
    Player(int id);
    ~Player();

    // Accessors
    int getId() const;
    int getColor() const;
    int getMoney() const;
    
    int setMoney(int money);
    void getPaid(int amount);
    void buyUnit(EntityType unitType);
    void buyUnit(int amount);

protected:
    const int id_;
    const int color_;
    int money_;
};


#endif
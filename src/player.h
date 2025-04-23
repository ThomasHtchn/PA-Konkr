#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include <memory>

class Player : public std::enable_shared_from_this<Player> {
public:
    Player(int id, int color, int startingMoney);
    ~Player();

    // Accessors
    int getId() const;
    int getColor() const;
    int getMoney() const;
    
    int setMoney(int money);

protected:
    const int id_;
    const int color_;
    int money_;
};


#endif // PLAYER_H
//#include "player.cpp"
#include "map.h"
#include "tile.h"

#include <iostream>

int main()
{
    // Player player(1, 0xFF0000, 100);
    // std::cout << "Player ID: " << player.getId() << std::endl;
    // std::cout << "Player money: " << player.getMoney() << std::endl;

    // player.setMoney(200);
    // std::cout << "Player money after setting: " << player.getMoney() << std::endl;
    // player.setMoney(-50);   
    // std::cout << "Player money after setting negative: " << player.getMoney() << std::endl;
    Map map;
    map.loadFromASCII("../assets/maps/map1.txt");
}

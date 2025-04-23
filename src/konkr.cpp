//#include "player.cpp"
#include "map.h"
#include "tile.h"
#include "renderer.h"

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

    Renderer renderer(800, 600);
    if (!renderer.init()) return -1;

    bool running = true;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
        }

        renderer.render(map.getTiles());
        SDL_Delay(16);  // 
    }

    return 0;
}

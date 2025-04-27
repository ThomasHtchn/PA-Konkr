#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL2/SDL.h>
#include <map>
#include "renderer.h"
#include "eventhandler.h"
#include "map.h"

struct Cube {
    float x, y, z;
};

class GameManager {
public:
    GameManager();
    ~GameManager();

    Cube axialToCube(float q, float r);
    Cube cubeRound(Cube c);
    std::pair<int, int> mouseToHex(int mouse_x, int mouse_y, int screen_width, int screen_height, float tile_size);
    void onMouseClick(int x, int y);
    void onKeyPress(SDL_Keycode key);
    std::pair<int, int> pixelToHex(int x, int y, int size);
    void run();

    Map map_;
    Renderer renderer_;
    EventHandler event_handler_;
    SDL_Event event_;
    bool running_;
    bool in_selection_;
    std::pair<int,int> selected_tile_;
};

#endif
#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <map>
#include <utility>
#include "tile.h"

class Renderer {
public:
    Renderer(int screenWidth, int screenHeight);
    ~Renderer();

    bool init();
    void render(const std::map<std::pair<int, int>, Tile>& tiles);
    void clear();
    void present();
    void cleanup();
    int getTileSize();
    int getScreenWidth();
    int getScreenHeight();

private:
    SDL_Window* window_;
    SDL_Renderer* sdlRenderer_;
    int screen_width_;
    int screen_height_;
    int tile_size_;
    void drawFilledHexagon(int cx, int cy, int size, SDL_Color color);
    void drawHexagon(int x, int y, int size, SDL_Color color);
    std::pair<int, int> hexToPixel(int q, int r, int size);
};

#endif
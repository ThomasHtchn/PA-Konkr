#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <utility>
#include <SDL_ttf.h>
#include <string>
#include "tile.h"
#include "map.h"
#include "player.h"

class Renderer {
public:
    Renderer(int screenWidth, int screenHeight);
    ~Renderer();

    bool init();
    void render(Map& map, const Player& currentPlayer, bool end);
    void clear();
    void present();
    void cleanup();
    int getTileSize();
    int getScreenWidth();
    int getScreenHeight();
    SDL_Color getTileColor(Tile tile);
    void displaySprite(Tile& tile, int x, int y);
    void loadIcons();
    void renderUI(const Player& player);
    void drawText(std::string text, int x, int y, int colorId);
    void initUiButtons();
    std::vector<SDL_Rect> getButtons() const;
    void displayWinner(const Player& player);

private:
    SDL_Window* window_;
    SDL_Renderer* sdl_renderer_;
    std::unordered_map<EntityType, SDL_Texture*> textures_;
    std::vector<SDL_Rect> ui_buttons_;
    TTF_Font* font_;
    int screen_width_;
    int screen_height_;
    int tile_size_;
    void drawFilledHexagon(int cx, int cy, int size, SDL_Color color);
    void drawHexagon(int x, int y, int size, SDL_Color color);
    std::pair<int, int> hexToPixel(int q, int r, int size);
};

#endif
#include "renderer.h"

#include <cmath>
#include <iostream>

Renderer::Renderer(int screenWidth, int screenHeight): 
    window_(nullptr), sdl_renderer_(nullptr), screen_width_(screenWidth), screen_height_(screenHeight), tile_size_(30) {}

Renderer::~Renderer(){
    cleanup();
}

bool Renderer::init(){
    if(SDL_Init(SDL_INIT_VIDEO) < 0){
        std::cerr << "SDL Init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    window_ = SDL_CreateWindow("Konkr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               screen_width_, screen_height_, SDL_WINDOW_SHOWN);

    if(!window_){
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        return false;
    }

    sdl_renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    if(!sdl_renderer_){
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        return false;
    }
    loadIcons();

    return true;
}

void Renderer::loadIcons(){
    textures_[EntityType::TOWN] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/town.png");
    if(!textures_[EntityType::TOWN]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::TOWER] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/tower.png");
    if(!textures_[EntityType::TOWER]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::VILLAGER] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/villager.png");
    if(!textures_[EntityType::VILLAGER]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::SPEARMAN] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/spearman.png");
    if(!textures_[EntityType::SPEARMAN]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::KNIGHT] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/knight.png");
    if(!textures_[EntityType::KNIGHT]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::SUPERKNIGHT] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/super_knight.png");
    if(!textures_[EntityType::SUPERKNIGHT]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::BANDIT] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/bandit.png");
    if(!textures_[EntityType::BANDIT]) printf("Error : load texture : %s\n",SDL_GetError());
    textures_[EntityType::CAMP] = IMG_LoadTexture(sdl_renderer_, "../assets/icons/camp.png");
    if(!textures_[EntityType::CAMP]) printf("Error : load texture : %s\n",SDL_GetError());
}

void Renderer::clear(){
    SDL_SetRenderDrawColor(sdl_renderer_, 11, 127, 171, 1);  // Chill blue
    SDL_RenderClear(sdl_renderer_);
}

void Renderer::present(){
    SDL_RenderPresent(sdl_renderer_);
}

void Renderer::cleanup(){
    if(sdl_renderer_)
        SDL_DestroyRenderer(sdl_renderer_);
    if(window_)
        SDL_DestroyWindow(window_);
    for (auto& pair : textures_) {
        if (pair.second != nullptr) {
            SDL_DestroyTexture(pair.second);
        }
    }
    textures_.clear();
    SDL_Quit();
}

int Renderer::getTileSize(){
    return tile_size_;
}

int Renderer::getScreenWidth(){
    return screen_width_;
}

int Renderer::getScreenHeight(){
    return screen_height_;
}

std::pair<int, int> Renderer::hexToPixel(int q, int r, int size){
    float x = size * std::sqrt(3) * (q + r / 2.0f);
    float y = size * 3.0f / 2.0f * r;
    return {static_cast<int>(x), static_cast<int>(y)};
}

void Renderer::drawHexagon(int cx, int cy, int size, SDL_Color color){
    SDL_SetRenderDrawColor(sdl_renderer_, color.r, color.g, color.b, color.a);

    for (int i = 0; i < 6; ++i) {
        float angle_deg = 60.0f * i - 30.0f;  // Pointy top starts at -30°
        float angle_rad = M_PI / 180.0f * angle_deg;
        int x1 = cx + size * std::cos(angle_rad);
        int y1 = cy + size * std::sin(angle_rad);
        float angle_rad2 = M_PI / 180.0f * (angle_deg + 60.0f);
        int x2 = cx + size * std::cos(angle_rad2);
        int y2 = cy + size * std::sin(angle_rad2);
        SDL_RenderDrawLine(sdl_renderer_, x1, y1, x2, y2);
    }
}

void Renderer::drawFilledHexagon(int cx, int cy, int size, SDL_Color col){
    // build 6 vertices + 1 center
    SDL_Vertex V[7];
    // corner verts
    for(int i=0; i<6; ++i){
        float ang = (60.0f * i - 30.0f) * float(M_PI/180.0);
        V[i].position.x = cx + size * std::cos(ang);
        V[i].position.y = cy + size * std::sin(ang);
        V[i].color = col;
        V[i].tex_coord = {0,0};
    }
    // center vertex at index 6
    V[6].position.x = float(cx);
    V[6].position.y = float(cy);
    V[6].color = col;
    V[6].tex_coord = {0,0};

    // build index list: 6 triangles fan from center
    int idx[18];
    for(int i=0; i<6; ++i){
        idx[3*i+0] = 6;           // center
        idx[3*i+1] = i;           // corner i
        idx[3*i+2] = (i+1)%6;     // corner i+1
    }

    // render the mesh
    SDL_RenderGeometry(
      sdl_renderer_,
      /*texture=*/nullptr,
      V, 7,   // 7 verts
      idx, 18 // 18 indices
    );
}

// Return the color the tile should have
SDL_Color Renderer::getTileColor(Tile tile){
    SDL_Color color;
    switch(tile.getType()){
        //case TileType::WATER: color = {0, 0, 255, 255}; break;
        case TileType::FOREST: 
            color = {0, 255, 0, 255}; 
            break;
        case TileType::PLAYABLE: 
            color = {200, 200, 200, 255}; 
            break;
        case TileType::TOWN:
            if (tile.getOwner() == 0) {
                color = {255, 0, 0, 255}; // Red for player 0
                break;
            } else if (tile.getOwner() == 1) {
                color = {0, 0, 255, 255}; // Blue for player 1
                break;
            } else {
                color = {255, 255, 0, 255}; // Yellow for other players
                break;
            }
        case TileType::OWNED:
            if(tile.getOwner() == 0) {
                color = {255, 0, 0, 100}; // Red for player 0
            } else if (tile.getOwner() == 1) {
                color = {0, 0, 255, 100}; // Blue for player 1
            } else {
                color = {255, 255, 0, 100}; // Yellow for other players
            }
            break;
        default: 
            color = {255, 255, 255, 255}; 
            break;
    }
    return color;
}

void Renderer::displaySprite(const Tile& tile, int x, int y){
    if (tile.hasEntity()) {
        SDL_Rect dst;
        dst.w = 32; // width of the sprite
        dst.h = 32; // height of the sprite
        dst.x = (x + screen_width_/2) - dst.w/2;
        dst.y = (y + screen_height_/2) - dst.h/2;
        
        SDL_RenderCopy(sdl_renderer_, textures_[tile.getEntity().getType()], nullptr, &dst);
    }
}

void Renderer::render(Map& map){
    clear();

    for(auto& [coord, tile] : map.getTiles()){
        auto [x, y] = hexToPixel(coord.first, coord.second, tile_size_);

        drawFilledHexagon(x + screen_width_ / 2, y + screen_height_ / 2, tile_size_, getTileColor(tile));
        displaySprite(tile, x, y);
    }
    present();
}
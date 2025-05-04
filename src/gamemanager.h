#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL2/SDL.h>
#include <map>
#include "renderer.h"
#include "eventhandler.h"
#include "map.h"
#include "player.h"
#include <string>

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
    void run(std::string mapPath);
    std::vector<Entity> getPlayerUnits(int playerId);
    void initializePlayers(int numPlayers);
    void endTurn();
    Player& getCurrentPlayer();
    bool clickOnUI(int mouseX, int mouseY);
    bool canCaptureWith(Tile tile, Entity entity);
    void captureTile(Tile& destinationTile, Tile& originTile);
    bool canMergeUnit(Tile destinationTile, Tile originTile);
    void mergeUnit(Tile& destinationTile, Tile& originTile);
    bool canMoveThere(Tile& destinationTile, int playerId);
    void placeNewUnit(Tile& destinationTile, Entity entity);
    void mergeNewUnit(Tile& destinationTile);
    bool canMergeWithNewUnit(Tile destinationTile, Entity entity);
    void payPlayers();
    void BuyEntity(Player& player, EntityType type, int price);
    void resetUnitsMove();
    void debitPlayer(Player& player, EntityType type);
    void mutinateTroups(Player& player);
    void checkTilesConnexion(int playerId);
    void moveBandits();
    void checkWin(TileType tileCaptured);

    Map map_;
    Renderer renderer_;
    EventHandler event_handler_;
    SDL_Event event_;
    bool running_;
    bool player_won_;

    std::vector<Player> players_;
    int current_player_;

    bool in_selection_;
    std::pair<int,int> selected_tile_;

    bool buying_;
    Entity entity_bought_;
};

#endif
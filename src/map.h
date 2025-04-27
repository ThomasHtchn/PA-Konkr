#ifndef MAP_H
#define MAP_H

#include "tile.h"
#include "entity.h"
#include <map>
#include <vector>
#include <set>
#include <string>

class Map {
public:
    Map();
    Map(int width, int height, int numPlayers);
    ~Map();

    int getWidth() const;
    int getHeight() const;
    int getNumPlayers() const;
    std::map<std::pair<int, int>, Tile>& getTiles();

    Tile* getTileAt(int q, int r);
    std::vector<Tile*> getNeighbors(int q, int r) const;
    std::vector<Tile*> getNeighborsOfPlayer(int playerId) const;
    void loadFromASCII(const std::string& filename);

private:
    int width_;
    int height_;
    int num_players_;
    std::map<std::pair<int, int>, Tile> tiles_; 
};  

#endif
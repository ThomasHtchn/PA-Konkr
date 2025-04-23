#ifndef TILE.H
#define TILE_H

#include "entity.h"

class Tile {
public:
    Tile();
    Tile(int q, int r, TileType type);
    ~Tile();

    TileType getType() const;
    int getQ() const;
    int getR() const;

private:
    TileType type_;
    Entity entity_;
    int color_;
    int q_;
    int r_; 
};

enum class TileType {
    WATER,
    FOREST,
    PLAYABLE
};

#endif
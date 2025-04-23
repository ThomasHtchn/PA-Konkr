#include "tile.h"

Tile::Tile(int q, int r, TileType type) 
    : type_(type), q_(q), r_(r) {
}

TileType Tile::getType() const {
    return type_;
}
int Tile::getQ() const {
    return q_;
}
int Tile::getR() const {
    return r_;
}
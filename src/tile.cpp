#include "tile.h"

Tile::Tile(int q, int r, TileType type) 
    : type_(type), q_(q), r_(r){
}
Tile::Tile() = default;
Tile::~Tile() = default;

TileType Tile::getType() const{
    return type_;
}
int Tile::getQ() const{
    return q_;
}
int Tile::getR() const{
    return r_;
}
int Tile::getOwner() const{
    return player_id_;
}


void Tile::setOwner(int owner){
    player_id_ = owner;
}
void Tile::setTown(bool isTown){
    is_town_ = isTown;
}
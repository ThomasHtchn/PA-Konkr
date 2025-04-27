#include "tile.h"
#include <iostream>

Tile::Tile(int q, int r, TileType type) 
    : type_(type), q_(q), r_(r), has_entity_(false){
}

Tile::Tile()
    : type_(TileType::WATER), q_(0), r_(0), player_id_(-1), is_town_(false), has_entity_(false) {}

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

void Tile::setType(TileType type){
    type_ = type;
    is_town_ = (type == TileType::TOWN);
}

void Tile::setTown(bool isTown){
    is_town_ = isTown;
}
bool Tile::isTown(){
    return is_town_;
}
void Tile::setEntity(Entity entity){
    entity_ = entity;
    has_entity_ = true;
}
bool Tile::hasEntity() const{
    return has_entity_;
}
Entity Tile::getEntity() const{
    return entity_;
}
void Tile::removeEntity(){
    has_entity_ = false;
}
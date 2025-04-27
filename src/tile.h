#ifndef TILE_H
#define TILE_H

#include "entity.h"

enum class TileType {
    WATER,
    FOREST,
    PLAYABLE,
    TOWN,
    OWNED,
    UNOWNED,
};

class Tile {
public:
    Tile(int q, int r, TileType type);
    Tile();
    ~Tile();

    TileType getType() const;
    int getQ() const;
    int getR() const;
    int getOwner() const;

    void setOwner(int owner);
    void setTown(bool isTown);
    void setType(TileType);
    bool isTown();
    void setEntity(Entity entity);
    bool hasEntity() const;
    Entity getEntity() const;
    void removeEntity();

private:
    TileType type_;
    Entity entity_;
    bool has_entity_;
    int color_;
    int q_;
    int r_;
    int player_id_;
    bool is_town_;
};

#endif
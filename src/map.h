#ifndef MAP_H
#define MAP_H

#include <vector>
#include "tile.h"

class Map {
public:
    Map(int width, int height, int numColors);
    ~Map();

    int getWidth() const;
    int getHeight() const;
    int getNumColors() const;

    Tile getTile(int q, int r) const;
    void setTile(int q, int r, const Tile& tile);

private:
    int width_;
    int height_;
    int num_colors_;
    std::vector<std::vector<Tile>> tiles_; 
};

#endif
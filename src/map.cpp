#include "map.h"
#include <fstream>
#include <iostream>
#include <cctype>

Map::Map() = default;

Map::Map(int width, int height, int numPlayers): width_(width), height_(height), num_players_(numPlayers){};

Map::~Map() = default;

int Map::getWidth() const{
    return width_;
}
int Map::getHeight() const{
    return height_;
}
int Map::getNumPlayers() const{
    return num_players_;
}

std::map<std::pair<int, int>, Tile>& Map::getTiles(){
    return tiles_;
}

Tile* Map::getTileAt(int q, int r){
    auto it = tiles_.find({q, r});
    return (it != tiles_.end()) ? &it->second : nullptr;
}

// Load the map from the ascii file specified as filename
void Map::loadFromASCII(const std::string& filename){
    std::ifstream file(filename);
    if(!file){
        std::cerr << "Could not open file: " << filename << std::endl;
        return;
    }

    //int height = 0, width = 0, numPlayers = 0;
    file >> height_ >> width_ >> num_players_;
    file.ignore(); // skip empty lines

    tiles_.clear();

    std::string line;
    for(int row = 0; row < height_; ++row){
        std::getline(file, line);
        if(line.length() < width_){
            std::cerr << "Warning: ligne " << row << " inferieur à la la largeur de la carte\n";
            continue;
        }

        int r = row - height_ / 2;

        for(int col = 0; col < width_; ++col){
            char c = line[col];
            int q = col - width_ / 2;

            if(c == '.'){
                continue; // skip water tiles
            }
            else {
                //printf("%c (%d, %d)\n", c, q, r);
                bool has_entity = false;
                Entity ent;
                int owner = 0;
                TileType type;
                if(c=='f'){
                    type = TileType::FOREST;
                }
                else if (c == 'n'){
                    type = TileType::UNOWNED;
                }
                else if (c == '1' || c == '2')
                {
                    type = TileType::OWNED;
                    owner = c - '0';
                }
                else if (c == 'T' || c == 'U')
                {
                    type = TileType::TOWN;
                    owner = c - 'T' + 1; //T = player 1, U = player 2 ...
                    has_entity = true;
                    ent.setType(EntityType::TOWN, 2, false);
                }
                else if (c == 'A' || c == 'B')
                {
                    has_entity = true;
                    type = TileType::OWNED;
                    owner = c - 'A' + 1;
                }
                else
                {
                    type = TileType::PLAYABLE;
                }
                Tile tile(q, r, type);
                tile.setTown(false);
                tile.setOwner(owner);

                if(owner != 0)
                    std::cout << "owner id : " << owner << std::endl;
            
                if(type == TileType::TOWN){
                    tile.setTown(true);
                }

                if(has_entity == true){
                    ent.setOwner(tile.getOwner());
                    tile.setEntity(ent);
                }
                tiles_[{q, r}] = tile;
                //std::cout << "tile created at " << tile.getQ() << ", " << tile.getR() << std::endl;
            }

        }
    }

    std::cout << "Map loaded: " << width_ << "x" << height_ << ", " << num_players_ << " players\n";
}


std::map<std::pair<int, int>, Tile>
getNeighbors(int q,
             int r,
             const std::map<std::pair<int, int>, Tile>& tiles)
{
    static const std::pair<int, int> directions[6] = {
        { 1,  0}, { 1, -1}, { 0, -1},
        {-1,  0}, {-1,  1}, { 0,  1}
    };

    std::map<std::pair<int, int>, Tile> neighbors;

    for (const auto& [dq, dr] : directions) {
        int nq = q + dq;
        int nr = r + dr;
        auto it = tiles.find({nq, nr});
        if (it != tiles.end()) {
            // Construct a fresh Tile with the same type as the one in 'tiles'
            TileType type = it->second.getType();
            neighbors.emplace(
                std::make_pair(nq, nr),
                Tile(nq, nr, type)
            );
        }
    }

    return neighbors;
}
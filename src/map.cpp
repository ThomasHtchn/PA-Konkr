#include "map.h"
#include <fstream>
#include <iostream>
#include <cctype>

Map::Map() = default;

Map::Map(int width, int height, int numColors): width_(width), height_(height), num_colors_(numColors){};

Map::~Map() = default;

int Map::getWidth() const{
    return width_;
}
int Map::getHeight() const{
    return height_;
}
int Map::getNumColors() const{
    return num_colors_;
}
std::map<std::pair<int, int>, Tile> Map::getTiles(){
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

    int height = 0, width = 0, numPlayers = 0;
    file >> height >> width >> numPlayers;
    file.ignore(); // skip empty lines

    tiles_.clear();

    std::string line;
    for(int row = 0; row < height; ++row){
        std::getline(file, line);
        if(line.length() < width){
            std::cerr << "Warning: ligne " << row << " inferieur à la la largeur de la carte\n";
            continue;
        }

        int r = row - height / 2;

        for(int col = 0; col < width; ++col){
            char c = line[col];
            int q = col - width / 2;

            if(c == '.'){
                continue; // skip water tiles
            }
            // else{
            //     TileType type;
            //     if(c == 'f'){
            //         type = TileType::FOREST;
            //     } 
            //     else if (std::isdigit(c) || c == 'n'){ // neutral or player owned
            //         type = TileType::PLAYABLE;
            //     } 
            //     else if (std::isupper(c)){ // Town
            //         type = TileType::TOWN;
            //     }
            //     else {
            //         type = TileType::PLAYABLE;
            //     }
            //     Tile tile(q, r, type);

            //     if(std::isdigit(c)){
            //         int owner = c - '0';
            //         tile.setOwner(owner);
            //         std::cout << "owner id = " << owner << std::endl;
            //     }
            //     else if(std::isupper(c)){
            //         int owner = (c - 'T' + 1); // T=player 1, U=player 2...
            //         tile.setOwner(owner);
            //         tile.setTown(true);
            //         std::cout << "town created, owner id = " << owner << std::endl;
            //     }

            //     tiles_[{q, r}] = tile;
            // }
            else {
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
                }
                else if (c == 'T' || c == 'U')
                {
                    type = TileType::TOWN;
                }
                else
                {
                    type = TileType::PLAYABLE;
                }
                Tile tile(q, r, type);

                if(type == TileType::OWNED){
                    int owner = c - '0';
                    tile.setOwner(owner);
                }
                else if(type == TileType::TOWN){
                    int owner = (c - 'T' + 1); // T=player 1, U=player 2...
                    tile.setOwner(owner);
                    tile.setTown(true);
                }
                tiles_[{q, r}] = tile;
            }

        }
    }

    std::cout << "Map loaded: " << width << "x" << height << ", " << numPlayers << " players\n";
}

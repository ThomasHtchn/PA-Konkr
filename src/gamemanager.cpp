#include "gamemanager.h"
#include <iostream>

GameManager::GameManager() : renderer_(800, 600), map_(), event_handler_(), event_(), running_(false), in_selection_(false),  current_player_(0), buying_(false){
    event_handler_.setMouseClickCallback([this](int x, int y) { onMouseClick(x, y); });
    event_handler_.setKeyPressCallback([this](SDL_Keycode key) { onKeyPress(key); });
}

GameManager::~GameManager() = default;

void GameManager::initializePlayers(int numPlayers) {
    for (int i = 0; i < numPlayers; ++i) {
        players_.push_back(Player(i+1));
    }
}

void GameManager::run() {
    if (!renderer_.init()) return;

    map_.loadFromASCII("../assets/maps/mapvillager.txt");
    initializePlayers(map_.getNumPlayers());

    running_ = true;

    while (running_) {
        while (SDL_PollEvent(&event_)) {
            running_ = event_handler_.handleEvents(event_);
        }

        renderer_.render(map_, getCurrentPlayer());
        SDL_Delay(16);  // 16ms
    }
    //renderer_.cleanup();
}

Cube GameManager::axialToCube(float q, float r) {
    float x = q;
    float z = r;
    float y = -x - z;
    return {x, y, z};
}

Cube GameManager::cubeRound(Cube c) {
    int rx = round(c.x);
    int ry = round(c.y);
    int rz = round(c.z);

    float dx = fabs(rx - c.x);
    float dy = fabs(ry - c.y);
    float dz = fabs(rz - c.z);

    if (dx > dy && dx > dz) rx = -ry - rz;
    else if (dy > dz) ry = -rx - rz;
    else rz = -rx - ry;

    return {(float)rx, (float)ry, (float)rz};
}

std::pair<int, int> GameManager::mouseToHex(int mouse_x, int mouse_y, int screen_width, int screen_height, float tile_size) {
    float px = mouse_x - screen_width / 2.0f;
    float py = mouse_y - screen_height / 2.0f;

    float q = (sqrt(3)/3 * px - 1.0/3 * py) / tile_size;
    float r = (2.0/3 * py) / tile_size;

    Cube c = cubeRound(axialToCube(q, r));
    return {int(c.x), int(c.z)};  // axial (q, r)
}

bool GameManager::clickOnUI(int mouseX, int mouseY){
    if (mouseY >= renderer_.getScreenHeight() - 100) {
        if(mouseX >= 200 && mouseX <= 232){
            // Buy Villager
            std::cout << "buy villager" << std::endl;
            //Remove money from player
            //getCurrentPlayer().buyEntity(EntityType::VILLAGER);
            entity_bought_ = Entity(EntityType::VILLAGER, 1, true);
            entity_bought_.setOwner(current_player_);
            buying_ = true;
        } else if(mouseX >= 260 && mouseX <= 292){
            // Buy Villager
            std::cout << "buy spearman" << std::endl;
        } else if(mouseX >= 320 && mouseX <= 352){
            // Buy Villager
            std::cout << "buy knight" << std::endl;
        } else if(mouseX >= 380 && mouseX <= 412){
            // Buy Villager
            std::cout << "buy super knight" << std::endl;
        } else if(mouseX >= 440 && mouseX <= 472){
            // Buy Villager
            std::cout << "buy tower" << std::endl;
        } else if(mouseX >= 560 && mouseX <= 670){
            // Buy Villager
            std::cout << "End turn" << std::endl;
        }
        in_selection_ = false;
        return true;
    } else {
        return false;
    }
}


void GameManager::onMouseClick(int x, int y){
    std::cout << "Mouse clicked at (" << x << ", " << y << ")" << std::endl;
    std::pair<int, int> qr_pair = mouseToHex(x, y, renderer_.getScreenWidth(), renderer_.getScreenHeight(), renderer_.getTileSize());
    std::cout << "Converted to hex coordinates: (" << qr_pair.first << ", " << qr_pair.second << ")" << std::endl;

    auto it = map_.getTiles().find({qr_pair.first, qr_pair.second});

    if (it != map_.getTiles().end()){
        auto clickedTile = it->second;

        // pour tester les fonctionalités 
        bool ctrlHeld = (SDL_GetModState() & KMOD_CTRL);
        if (ctrlHeld) {
            std::pair<int, int> qr = mouseToHex(
                x, y,
                renderer_.getScreenWidth(),
                renderer_.getScreenHeight(),
                renderer_.getTileSize());

            auto it = map_.getTiles().find({qr.first, qr.second});
            if (it != map_.getTiles().end()) {
                Tile& clicked = it->second;

                // place a tower only on empty, non-forest tiles
                if (!clicked.hasEntity() && clicked.getType() != TileType::FOREST) {
                    clicked.setEntity(Entity{EntityType::TOWER,  3, false});
                    clicked.setOwner(current_player_);
                    clicked.setType(TileType::OWNED);
                }
            }
            return;
        }

        bool shiftHeld = (SDL_GetModState() & KMOD_LSHIFT);
        if (shiftHeld) {
            std::pair<int, int> qr = mouseToHex(
                x, y,
                renderer_.getScreenWidth(),
                renderer_.getScreenHeight(),
                renderer_.getTileSize());

            auto it = map_.getTiles().find({qr.first, qr.second});
            if (it != map_.getTiles().end()) {
                Tile& clicked = it->second;

                // place a tower only on empty, non-forest tiles
                if (!clicked.hasEntity() && clicked.getType() != TileType::FOREST) {
                    clicked.setEntity(Entity{EntityType::KNIGHT,  3, true});
                    clicked.setOwner((2));
                    clicked.setType(TileType::OWNED);
                }
            }
            return;
        }

        if(buying_){
            Tile& destination_tile = map_.getTiles().at(qr_pair);
            destination_tile.setEntity(entity_bought_);
            destination_tile.setOwner(entity_bought_.getOwner());
            std::cout << "Placed entity" << std::endl;
            buying_ = false;
        }

        if(in_selection_){
            Tile& origin_tile = map_.getTiles().at(selected_tile_);
            Tile& destination_tile = map_.getTiles().at(qr_pair);

            int owner = origin_tile.getOwner();
            auto neighbors = map_.getNeighborsOfPlayer(owner);

            bool protected_by_town = false;
            bool protected_by_tower = false;
            bool can_move = false ;
            for (Tile* t : neighbors){
                if(t->getQ() == destination_tile.getQ()&&
                   t->getR() == destination_tile.getR()){
                    can_move = true;
                    break;
                   }
            }
            if(!can_move)
            {
                in_selection_ = false; 
                return;
            }

            for (Tile* t : map_.getNeighbors(destination_tile.getQ(),destination_tile.getR())){
                if(t->hasEntity() && t->getEntity().getType() == EntityType::TOWN
                    && t->getOwner() != origin_tile.getOwner()
                    && origin_tile.getEntity().getPower()<2){
                    protected_by_town = true;
                    break;
                }
            }
            for (Tile* t : map_.getNeighbors(destination_tile.getQ(),destination_tile.getR())){
                if(t->hasEntity() && t->getEntity().getType() == EntityType::TOWER
                    && t->getOwner() != origin_tile.getOwner()
                    && origin_tile.getEntity().getPower()<3){
                    protected_by_tower = true;
                    break;
                }
            }
            if(protected_by_town || protected_by_tower){
                in_selection_ = false;
                return;
            }
            // Check if the destination tile is empty and not a forest
            if(!destination_tile.hasEntity() && destination_tile.getType() != TileType::FOREST){
                destination_tile.setEntity(origin_tile.getEntity());
                origin_tile.removeEntity();
                in_selection_ = false;
                destination_tile.setOwner(origin_tile.getOwner());
                destination_tile.setType(TileType::OWNED);
            }
            // Check if the destination tile has an entity of the same type of the same player and that the origin != dest
            else if(destination_tile.hasEntity() && destination_tile.getEntity() == origin_tile.getEntity() && destination_tile.getQ() != origin_tile.getQ())
            {
                Entity destination_entity = destination_tile.getEntity() ;
                if(destination_tile.getEntity().getType() == EntityType::VILLAGER )
                {
                    destination_tile.setEntity(Entity{EntityType::SPEARMAN, 2, true});
                    origin_tile.removeEntity();
                    in_selection_ = false;
                    destination_tile.setOwner(origin_tile.getOwner());
                    destination_tile.setType(TileType::OWNED);
                }
                else if(destination_tile.getEntity().getType() == EntityType::SPEARMAN )
                {
                    destination_tile.setEntity(Entity{EntityType::KNIGHT, 3 , true});
                    origin_tile.removeEntity();
                    in_selection_ = false;
                    destination_tile.setOwner(origin_tile.getOwner());
                    destination_tile.setType(TileType::OWNED);
                }
                else if(destination_tile.getEntity().getType() == EntityType::KNIGHT )
                {
                    destination_tile.setEntity(Entity{EntityType::SUPERKNIGHT, 4 , true});
                    origin_tile.removeEntity();
                    in_selection_ = false;
                    destination_tile.setOwner(origin_tile.getOwner());
                    destination_tile.setType(TileType::OWNED);
                }
            }
            // Check if the destination tile has an entity of the enemy 
            else if (destination_tile.hasEntity() && destination_tile.getEntity().getOwner() != origin_tile.getOwner()){
                if (origin_tile.getEntity().getPower() > destination_tile.getEntity().getPower()){
                    destination_tile.setEntity(origin_tile.getEntity());
                    origin_tile.removeEntity();
                    in_selection_ = false;
                    destination_tile.setOwner(origin_tile.getOwner());
                    destination_tile.setType(TileType::OWNED);

                }
                
            }
            in_selection_ = false;

            std::cout << "Did you move?" << std::endl;  
        
                
        }
        else{
            std::cout << "Clicked on tile at (" << clickedTile.getQ() << ", " << clickedTile.getR() << ")" << std::endl;
            TileType type = clickedTile.getType();
            switch (type) {
                case TileType::WATER:    printf("WATER\n"); break;
                case TileType::TOWN:     printf("TOWN\n"); break; 
                case TileType::OWNED:    printf("OWNED\n"); break;
                case TileType::UNOWNED:  printf("UNOWNED\n"); break;
                case TileType::FOREST:   printf("FOREST\n"); break;
                case TileType::PLAYABLE: printf("PLAYABLE\n"); break;
                default:                 printf("UNKNOWN\n");
            }
            if(clickedTile.hasEntity() && clickedTile.getEntity().isMoveable()){
                std::cout << "Selected unit of power " << clickedTile.getEntity().getPower() << std::endl;
                in_selection_ = true;
                selected_tile_ = {clickedTile.getQ(), clickedTile.getR()};
            }
        }

    } else {
        if(clickOnUI(x, y))
            std::cout << "Clicked on UI" << std::endl;
        else
            std::cout << "Clicked on nothing" << std::endl;
    }   
}

void GameManager::onKeyPress(SDL_Keycode key){
    std::cout << "Key pressed: " << SDL_GetKeyName(key) << std::endl;
    if (key == SDLK_RETURN) {  
        endTurn();
    }
}

std::vector<Entity> GameManager::getPlayerUnits(int playerId){
    std::vector<Entity> units;
    for (const auto& [coord, tile] : map_.getTiles()) {
        if(tile.hasEntity() && tile.getEntity().getOwner() == playerId){
            units.push_back(tile.getEntity());
        }
    }
    return units;
}

const Player& GameManager::getCurrentPlayer() const{
    return players_[current_player_];
}

void GameManager::endTurn() {
    current_player_ = ((current_player_ + 1) % players_.size());
    std::cout << "Player " << current_player_ << "'s turn!" << std::endl;
    in_selection_ = false;
}
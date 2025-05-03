#include "gamemanager.h"
#include <iostream>
#include <queue>
#include <random>
#include <ctime>
#include <vector>

GameManager::GameManager() : renderer_(800, 600), map_(), event_handler_(), event_(), running_(false), in_selection_(false),  current_player_(0), buying_(false){
    event_handler_.setMouseClickCallback([this](int x, int y) { onMouseClick(x, y); });
    event_handler_.setKeyPressCallback([this](SDL_Keycode key) { onKeyPress(key); });
}

GameManager::~GameManager() = default;

void GameManager::initializePlayers(int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        players_.push_back(Player(i));
    }
}

void GameManager::run() {
    if (!renderer_.init()) return;

    map_.loadFromASCII("../assets/maps/mapvillager.txt");
    initializePlayers(map_.getNumPlayers());

    running_ = true;
    player_won_ = false;

    while (running_ && !player_won_) {
        while (SDL_PollEvent(&event_)) {
            running_ = event_handler_.handleEvents(event_);
        }

        renderer_.render(map_, getCurrentPlayer(), false);
        SDL_Delay(16);  // 16ms
    }
    //std::cout << "Its the end" << std::endl;
    while (running_) {
        while (SDL_PollEvent(&event_)) {
            if (event_.type == SDL_QUIT) {
                running_ = false;
            }
        }
    
        renderer_.render(map_, getCurrentPlayer(), true);
        SDL_Delay(16);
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

void GameManager::BuyEntity(Player& player, EntityType type, int price){
    if(player.getMoney() >= price){
        entity_bought_ = Entity(type);
        entity_bought_.setOwner(player.getId());
        buying_ = true;
        in_selection_ = false;
        //player.buyUnit(price);
        std::cout << "Bought new unit" << std::endl;
    }
    else{
        std::cout << "You don't have enough money" << std::endl;
    }
}

void GameManager::debitPlayer(Player& player, EntityType type){
    switch(type){
        case EntityType::VILLAGER: player.buyUnit(10); break;
        case EntityType::TOWER: player.buyUnit(20); break;
        case EntityType::SPEARMAN: player.buyUnit(20); break;
        case EntityType::KNIGHT: player.buyUnit(40); break;
        case EntityType::SUPERKNIGHT: player.buyUnit(80); break;
        default: std::cout << "Error debit player: entity type unkown" << std::endl; break;
    }
    std::cout << "Player debited" << std::endl;
}

bool GameManager::clickOnUI(int mouseX, int mouseY){
    std::cout << "What am i buying?" << std::endl;
    if (mouseY >= renderer_.getScreenHeight() - 100) {
        if(mouseX >= 200 && mouseX <= 232){
            // buy Villager
            BuyEntity(getCurrentPlayer(), EntityType::VILLAGER, 10);

        } else if(mouseX >= 260 && mouseX <= 292){
            //std::cout << "buy spearman" << std::endl;
            BuyEntity(getCurrentPlayer(), EntityType::SPEARMAN, 20);

        } else if(mouseX >= 320 && mouseX <= 352){
            //std::cout << "buy knight" << std::endl;
            BuyEntity(getCurrentPlayer(), EntityType::KNIGHT, 40);

        } else if(mouseX >= 380 && mouseX <= 412){
            //std::cout << "buy super knight" << std::endl;
            BuyEntity(getCurrentPlayer(), EntityType::SUPERKNIGHT, 80);

        } else if(mouseX >= 440 && mouseX <= 472){
            //std::cout << "buy tower" << std::endl;
            BuyEntity(getCurrentPlayer(), EntityType::TOWER, 20);

        } else if(mouseX >= 620 && mouseX <= 730){
            std::cout << "End turn" << std::endl;
            endTurn();

        }
        return true;
    } else {
        return false;
    }
}

bool GameManager::canMoveThere(Tile& destinationTile, int playerId){
    auto neighbors = map_.getNeighborsOfPlayer(playerId);

    bool can_move = false ;
    for (Tile* t : neighbors){
        if(t->getQ() == destinationTile.getQ()&&
           t->getR() == destinationTile.getR()){
            can_move = true;
            break;
           }
    }
    return can_move;
}

bool GameManager::canCaptureWith(Tile tile, Entity entity){
    if(tile.getType() == TileType::FOREST)
        return false;
    if(tile.getOwner() == -1)
        return true;
    if(tile.hasEntity() && tile.getEntity().getPower() >= entity.getPower())
        return false;
    // checks if a neighbor is protecting
    for (Tile* t : map_.getNeighbors(tile.getQ(),tile.getR())){
        if(t->hasEntity() && t->getOwner() != entity.getOwner()){
            if(t->getEntity().getPower() >= entity.getPower())
                return false;
        }
    }
    return true;
}

void GameManager::captureTile(Tile& destinationTile, Tile& originTile){
    TileType typeOfCapturedTile = destinationTile.getType();
    destinationTile.setEntity(originTile.getEntity());
    originTile.removeEntity();
    in_selection_ = false;
    destinationTile.setOwner(originTile.getOwner());
    destinationTile.setType(TileType::OWNED);
    destinationTile.getEntity().setMoved(true);

    checkTilesConnexion((originTile.getOwner() + 1)%players_.size());
    checkWin(typeOfCapturedTile);
}

bool GameManager::canMergeUnit(Tile destinationTile, Tile originTile){
    if(destinationTile.getOwner() == originTile.getOwner()
    && destinationTile.hasEntity()
    && destinationTile.getEntity().getType() == originTile.getEntity().getType()
    && (destinationTile.getQ() != originTile.getQ() || destinationTile.getR() != destinationTile.getR())
    )
        return true;
    else
        return false;
}
void GameManager::mergeUnit(Tile& destinationTile, Tile& originTile){
    destinationTile.setEntity(Entity{destinationTile.getEntity().getPower()+1, originTile.getOwner()});
    originTile.removeEntity();
    destinationTile.setOwner(originTile.getOwner());
    destinationTile.setType(TileType::OWNED);
}
void GameManager::placeNewUnit(Tile& destinationTile, Entity entity){
    TileType typeOfCapturedTile = destinationTile.getType();
    entity.setMoved(true);
    destinationTile.setEntity(entity);
    destinationTile.setOwner(entity.getOwner());
    destinationTile.setType(TileType::OWNED);
    debitPlayer(getCurrentPlayer(), entity.getType());

    checkTilesConnexion((entity.getOwner() + 1)%players_.size());
    checkWin(typeOfCapturedTile);
}
void GameManager::mergeNewUnit(Tile& destinationTile){
    destinationTile.setEntity(Entity{destinationTile.getEntity().getPower()+1, destinationTile.getOwner()});
    debitPlayer(getCurrentPlayer(), destinationTile.getEntity().getType());
}
bool GameManager::canMergeWithNewUnit(Tile destinationTile, Entity entity){
    if(destinationTile.getOwner() == entity.getOwner()
    && destinationTile.hasEntity()
    && destinationTile.getEntity().getType() == entity.getType()
    )
        return true;
    else
        return false;
}

void GameManager::mutinateTroups(Player& player){
    for(auto& [pos, tile] : map_.getTiles()){
        if(tile.getOwner() == player.getId()){
            if(tile.hasEntity()){
                EntityType t = tile.getEntity().getType();
                if(t == EntityType::VILLAGER || t == EntityType::SPEARMAN || t == EntityType::KNIGHT || t == EntityType::SUPERKNIGHT){
                    tile.setEntity(Entity{EntityType::BANDIT});
                }
            }
        }
    } 
}

void GameManager::payPlayers(){
    std::cout << "Paying players" << std::endl;
    for(Player& player : players_){
        int count = 0;
        for(auto& [pos, tile] : map_.getTiles()){
            if(tile.getOwner() == player.getId()){
                count++;
                if(tile.hasEntity()){
                    switch(tile.getEntity().getType()){
                        case EntityType::BANDIT: count--; break;
                        case EntityType::CAMP: count--; break;
                        case EntityType::VILLAGER: count -= 2; break;
                        case EntityType::TOWER: count -= 2; break;
                        case EntityType::SPEARMAN: count -= 6; break;
                        case EntityType::KNIGHT: count -= 18; break;
                        case EntityType::SUPERKNIGHT: count -= 54; break;
                        default: break;
                    }
                }
            }
        }
        player.getPaid(count);
        if(player.getMoney() < 0){
            //Mutinate troups
            mutinateTroups(player);
            player.setMoney(0);
        }
    }
}

void GameManager::resetUnitsMove(){
    for(auto& [pos, tile] : map_.getTiles()){
        if(tile.hasEntity() && tile.getEntity().isMoveable()){
            tile.getEntity().setMoved(false);
        }
    }
}

void GameManager::checkTilesConnexion(int playerId){
    std::set<std::pair<int, int>> connected_tiles;
    std::queue<std::pair<int, int>> to_visit;

    // Start player town
    for (const auto& [coord, tile] : map_.getTiles()) {
    if (tile.getOwner() == playerId && tile.getType() == TileType::TOWN) {
        to_visit.push(coord);
        connected_tiles.insert(coord);
        break;
    }
    }
    // BFS search
    while (!to_visit.empty()) {
        auto [q, r] = to_visit.front(); to_visit.pop();

        for (Tile* neighbor : map_.getNeighbors(q, r)) {
            std::pair<int, int> neighbor_coord = {neighbor->getQ(), neighbor->getR()};
            if (neighbor->getOwner() == playerId && !connected_tiles.count(neighbor_coord)) {
                connected_tiles.insert(neighbor_coord);
                to_visit.push(neighbor_coord);
            }
        }
    }
    for (auto& [coord, tile] : map_.getTiles()) {
        if (tile.getOwner() == playerId && !connected_tiles.count(coord)) {
            tile.setOwner(-1); // set Neutral
            tile.setType(TileType::UNOWNED);
            if (tile.hasEntity()) {
                tile.setEntity(Entity(EntityType::BANDIT)); 
            }
        }
    }

}

void GameManager::onMouseClick(int x, int y){
    //std::cout << "Mouse clicked at (" << x << ", " << y << ")" << std::endl;
    std::pair<int, int> qr_pair = mouseToHex(x, y, renderer_.getScreenWidth(), renderer_.getScreenHeight(), renderer_.getTileSize());
    //std::cout << "Converted to hex coordinates: (" << qr_pair.first << ", " << qr_pair.second << ")" << std::endl;

    auto it = map_.getTiles().find({qr_pair.first, qr_pair.second});

    // Clicked on a map tile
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

        if(!buying_ && !in_selection_ && clickedTile.hasEntity() && clickedTile.getEntity().getOwner() != current_player_){
            std::cout << "It's player "  << current_player_ << "'s turn" << std::endl;
            return;
        }

        // The player want to place what he bought
        if(buying_){
            Tile& destination_tile = map_.getTiles().at(qr_pair);
            std::cout << "Player id : " << getCurrentPlayer().getId() << std::endl;
            if(!canMoveThere(destination_tile, getCurrentPlayer().getId()))
            {
                buying_ = false;
                std::cout << "You can't move There with your new unit" << std::endl;
                return;
            }
            if(destination_tile.getOwner() == getCurrentPlayer().getId()){
                if(destination_tile.hasEntity() && destination_tile.getEntity().getType() != EntityType::BANDIT){
                    if(canMergeWithNewUnit(destination_tile, entity_bought_)){
                        std::cout << "Merging with new unit" << std::endl;
                        mergeNewUnit(destination_tile);
                    }
                    else{
                        std::cout << "You can't merge units of different power: " << destination_tile.getEntity().getPower() << " and " << entity_bought_.getPower() << std::endl;
                    }
                }
                else{
                    std::cout << "Placing unit on my territory" << std::endl;
                    placeNewUnit(destination_tile, entity_bought_);
                }
            }
            // Clicked outside his territory
            else if(canCaptureWith(destination_tile, entity_bought_)){
                // Can capture new tile (neutral or enemy)
                placeNewUnit(destination_tile, entity_bought_);
                std::cout << "Captured new tile with new unit" << std::endl;
            }
            else{
                std::cout << "Can't place unit there" << std::endl;
            }
            buying_ = false;
            return;
        }

        // The player a has a unit selected
        if(in_selection_){
            Tile& origin_tile = map_.getTiles().at(selected_tile_);
            Tile& destination_tile = map_.getTiles().at(qr_pair);

            if(!canMoveThere(destination_tile, origin_tile.getOwner()))
            {
                in_selection_ = false;
                std::cout << "You can't move There" << std::endl;
                return;
            }
            // Clicked on his own territory
            if(destination_tile.getOwner() == origin_tile.getOwner()){
                if(destination_tile.hasEntity() && destination_tile.getEntity().getType() != EntityType::BANDIT){
                    if(canMergeUnit(destination_tile, origin_tile)){
                        std::cout << "Merging units" << std::endl;
                        mergeUnit(destination_tile, origin_tile);
                    }
                }
                else{
                    std::cout << "Moving unit on my territory" << std::endl;
                    captureTile(destination_tile, origin_tile);
                }
            }
            // Clicked outside his territory
            else if(canCaptureWith(destination_tile, origin_tile.getEntity())){
                // Can capture new tile (neutral or enemy)
                captureTile(destination_tile, origin_tile);
                std::cout << "Captured new tile" << std::endl; 
            }
            else{
                std::cout << "This tile is inaccessible/protected" << std::endl;
            }
            in_selection_ = false;         
        }
        else{
            //std::cout << "Clicked on tile at (" << clickedTile.getQ() << ", " << clickedTile.getR() << ")" << std::endl;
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
            if(clickedTile.hasEntity()){
                if(clickedTile.getEntity().isMoveable()){
                    if(!clickedTile.getEntity().alreadyMoved()){
                        std::cout << "Selected unit of power " << clickedTile.getEntity().getPower() << std::endl;
                        in_selection_ = true;
                        selected_tile_ = {clickedTile.getQ(), clickedTile.getR()};
                    }
                    else{
                        std::cout << "This unit has already moved" << std::endl;
                    }
                }
                else{
                    std::cout << "This unit can't be moved" << std::endl;
                }
            }
            else{
                std::cout << "This tile is empty" << std::endl;
            }
        }

    } else {
        if(!clickOnUI(x, y))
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
    for (auto& [coord, tile] : map_.getTiles()) {
        if(tile.hasEntity() && tile.getEntity().getOwner() == playerId){
            units.push_back(tile.getEntity());
        }
    }
    return units;
}

Player& GameManager::getCurrentPlayer(){
    return players_[current_player_];
}

void GameManager::moveBandits(){
    std::srand(std::time(nullptr));

    for (auto& [coord, tile] : map_.getTiles()) {
        if (tile.hasEntity() && tile.getEntity().getType() == EntityType::BANDIT) {
            auto neighbors = map_.getNeighbors(coord.first, coord.second);

            std::vector<Tile*> validMoves;
            for (auto& neighbor : neighbors) {
                if(!neighbor->hasEntity() && neighbor->getType() != TileType::FOREST){
                    validMoves.push_back(neighbor);
                }
            }

            if (!validMoves.empty()) {
                //std::cout << "Can move bandit" << std::endl;
                int index = std::rand() % validMoves.size();
                Tile* targetTile = validMoves[index];

                targetTile->setEntity(tile.getEntity());
                tile.removeEntity();
            }
        }
    }
}

void GameManager::endTurn() {
    current_player_ = ((current_player_ + 1) % players_.size());
    std::cout << "Player " << current_player_ << "'s turn!" << std::endl;
    in_selection_ = false;
    buying_ = false;
    // End of round if it's first player turn
    if(current_player_ == 0){
        payPlayers();
        moveBandits();
        resetUnitsMove();
    }
}

void GameManager::checkWin(TileType tileCaptured){
    if(tileCaptured == TileType::TOWN)
        player_won_ = true;
    std::cout << "Player " << current_player_ << " wins!" << std::endl;
}
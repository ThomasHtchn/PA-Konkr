#include "entity.h"

Entity::Entity(int playerId) : player_id_(playerId) {}

int Entity::getOwner() const {
    return player_id_;
}   
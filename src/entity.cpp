#include "entity.h"

Entity::Entity(int playerId) : player_id_(playerId) {}
Entity::Entity() = default;
Entity::~Entity() = default;

int Entity::getOwner() const{
    return player_id_;
}   
#include "entity.h"

Entity::Entity(EntityType type, int power) : entity_type_(type), power_(power) {}
Entity::Entity(): entity_type_(EntityType::VILLAGER), power_(1) {}
Entity::~Entity() = default;

int Entity::getOwner() const{
    return player_id_;
}
EntityType Entity::getType() const{
    return entity_type_;
}
int Entity::getPower() const{
    return power_;
}
void Entity::setOwner(int owner){
    player_id_ = owner;
}
void Entity::setType(EntityType type, int power){
    entity_type_ = type;
    power_ = power;
}
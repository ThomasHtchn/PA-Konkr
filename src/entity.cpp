#include "entity.h"

Entity::Entity(EntityType type, int power, bool moveable) : entity_type_(type), power_(power), moveable_(moveable) {}
Entity::Entity(): entity_type_(EntityType::VILLAGER), power_(1), moveable_(true) {}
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
void Entity::setType(EntityType type, int power, bool moveable){
    entity_type_ = type;
    power_ = power;
    moveable_ = moveable;
}
bool Entity::isMoveable(){
    return moveable_;
}

bool Entity::operator==(Entity const& other) const{
    return player_id_ == other.player_id_
    && entity_type_ == other.entity_type_
    && power_ == other.power_;
}

bool Entity::operator!=(Entity const& other) const {
    return !(*this == other);
}
#include "entity.h"
#include <cstdio>
#include <iostream>


Entity::Entity(EntityType type, int power, bool moveable) : entity_type_(type), power_(power), moveable_(moveable), moved_(false) {}
Entity::Entity(): entity_type_(EntityType::VILLAGER), power_(1), moveable_(true) {}

Entity::Entity(int power, int ownerId) : power_(power), moveable_(true), player_id_(ownerId), moved_(false){
    switch(power){
        case 2:
            entity_type_ = EntityType::SPEARMAN;
            break;
        case 3:
            entity_type_ = EntityType::KNIGHT;
            break;
        case 4:
            entity_type_ = EntityType::SUPERKNIGHT;
            break;
        default:
            printf("Error : only use this constructor for merging units");
    }
}

Entity::Entity(EntityType type) : entity_type_(type), moved_(false){
    switch(type){
        case EntityType::VILLAGER:
            power_ = 1;
            moveable_ = true;
            break;
        case EntityType::SPEARMAN:
            power_ = 2;
            moveable_ = true;
            break;
        case EntityType::KNIGHT:
            power_ = 3;
            moveable_ = true;
            break;
        case EntityType::SUPERKNIGHT:
            power_ = 4;
            moveable_ = true;
            break;
        case EntityType::TOWER:
            power_ = 2;
            moveable_ = false;
            break;
        case EntityType::BANDIT:
            power_ = 0;
            moveable_ = false;
            break;
        case EntityType::CAMP:
            power_ = 1;
            moveable_ = false;
            break;
        default:
            std::cout << "Error Entity constructor" << std::endl;
            break;
    }
}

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

void Entity::setMoved(bool value){
    moved_ = value;
}

bool Entity::alreadyMoved(){
    return moved_;
}
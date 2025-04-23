#ifndef ENTITY.H
#define ENTITY_H

class Entity {
public:
    Entity();
    Entity(int playerId);
    ~Entity();

    int getOwner() const;

private:
    int player_id_;
};
#endif
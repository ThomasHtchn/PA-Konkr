#ifndef ENTITY_H
#define ENTITY_H

enum class EntityType {
    VILLAGER,
    SPEARMAN,
    KNIGHT,
    SUPERKNIGHT,
    BANDIT,
    TOWN,
    CAMP,
    TOWER
};

class Entity {
public:
    Entity();
    Entity(EntityType type, int power);
    ~Entity();

    int getOwner() const;
    EntityType getType() const;
    int getPower() const;
    void setOwner(int owner);
    void setType(EntityType type, int power);

private:
    int player_id_;
    EntityType entity_type_;
    int power_;
};
#endif
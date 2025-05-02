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
    Entity(EntityType type, int power, bool moveable);
    Entity(int power, int ownerId);
    Entity(EntityType type);
    ~Entity();

    bool operator==(Entity const& other) const;
    bool operator!=(Entity const& other) const;


    int getOwner() const;
    EntityType getType() const;
    int getPower() const;
    void setOwner(int owner);
    void setType(EntityType type, int power, bool moveable);
    bool isMoveable();
    void setMoved(bool value);
    bool alreadyMoved();

private:
    int player_id_;
    EntityType entity_type_;
    bool moveable_;
    int power_;
    bool moved_;
};
#endif
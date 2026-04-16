#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "Weapon.h"

enum class AIState {
    AGGRESSIVE,
    DEFENSIVE,
    TACTICAL
};

class Character {
private:
    std::string name;
    int health, maxHealth, attackPower, level, critChance ;
    Weapon* weapon;

    AIState currentState;
    bool specialMoveUsed;
    bool hintUsed;

public:
    Character(std::string n, int h, int a, int c);
    virtual ~Character();

    // PURE VIRTUALS
    virtual void attack(Character& target) = 0;
    virtual void specialMove(Character& target) = 0;
    virtual void showHint(Character& opponent) = 0;

    friend std::ostream& operator<<(std::ostream& os, const Character& c);

    // CORE FUNCTIONS
    void takeDamage(int dmg);
    void heal(int amount);
    void equipWeapon(Weapon* w);
    void gainXP();
    void resetHealth();

    // GETTERS
    std::string getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttackPower() const;
    int getCritChance() const;

    bool hasUsedSpecial() const;
    void markSpecialUsed();

     bool hasUsedHint() const;
    void markHintUsed();
    bool isDefeated() const;
    int getCriticalMultiplier();

    Weapon* getWeapon() const;

    void AI_Turn(Character& opponent);
};
class Ninja : public Character {
public:
    Ninja(std::string n);

    void attack(Character& target) override;
    void specialMove(Character& target) override;
    void showHint(Character& opponent) override;
};

class Phantom : public Character {
public:
    Phantom(std::string n);

    void attack(Character& target) override;
    void specialMove(Character& target) override;
    void showHint(Character& opponent) override;
};

class Deadeye : public Character {
public:
    Deadeye(std::string n);

    void attack(Character& target) override;
    void specialMove(Character& target) override;
    void showHint(Character& opponent) override;
};

class Lvl3Helm : public Character {
public:
    Lvl3Helm(std::string n);

    void attack(Character& target) override;
    void specialMove(Character& target) override;
    void showHint(Character& opponent) override;
};

#endif
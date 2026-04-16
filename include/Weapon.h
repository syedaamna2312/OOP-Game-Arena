#ifndef WEAPON_H
#define WEAPON_H

#include <string>
class Character; // forward declaration

class Weapon {
protected:
    std::string name;
    int damage;
    int range;
    int weight;

public:
    Weapon(std::string n, int d, int r, int w);
    virtual void use(Character& target) = 0;
    virtual ~Weapon() {}
};

// Melee
class MeleeWeapon : public Weapon {
    int swingSpeed;

public:
    MeleeWeapon(std::string n, int d, int r, int w, int speed);
    void use(Character& target) override;
};

// Ranged
class RangedWeapon : public Weapon {
    int ammo;
    int maxAmmo;

public:
    RangedWeapon(std::string n, int d, int r, int w, int a, int mA);
    void use(Character& target) override;
};

#endif

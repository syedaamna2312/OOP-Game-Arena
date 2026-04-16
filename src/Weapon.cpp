#include "Weapon.h"
#include "Character.h"
#include <iostream>

Weapon::Weapon(std::string n, int d, int r, int w)
    : name(n), damage(d), range(r), weight(w) {}

// Melee
MeleeWeapon::MeleeWeapon(std::string n, int d, int r, int w, int speed)
    : Weapon(n, d, r, w), swingSpeed(speed) {}

void MeleeWeapon::use(Character& target) {
    std::cout << name << " swings at " << target.getName()
              << " with speed " << swingSpeed
              << " for " << damage << " damage.\n";

    target.takeDamage(damage);
}

// Ranged
RangedWeapon::RangedWeapon(std::string n, int d, int r, int w, int a, int mA)
    : Weapon(n, d, r, w), ammo(a), maxAmmo(mA) {}

void RangedWeapon::use(Character& target) {
    if (ammo > 0) {
        ammo--;
        std::cout << name << " shoots " << target.getName()
                  << " for " << damage << " damage.\n";

        target.takeDamage(damage);
    } else {
        std::cout << name << " is out of ammo!\n";
    }
}
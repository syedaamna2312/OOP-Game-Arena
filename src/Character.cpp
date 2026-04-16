#include "Character.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <string>
using namespace std;
Character::Character(std::string n, int h, int a, int c)
    : name(n), maxHealth(h), health(h), attackPower(a), critChance(c),
      level(1), weapon(nullptr),
      currentState(AIState::AGGRESSIVE),
      specialMoveUsed(false), hintUsed(false) {}

Character::~Character() {
    delete weapon;
}

// BASIC
void Character::takeDamage(int dmg) {
    health = std::max(0, health - dmg);
}

void Character::heal(int amount) {
    health = std::min(maxHealth, health + amount);
}

void Character::equipWeapon(Weapon* w) {
    if (weapon) delete weapon;
    weapon = w;
}

// GETTERS
std::string Character::getName() const { return name; }
int Character::getHealth() const { return health; }
int Character::getMaxHealth() const { return maxHealth; }
int Character::getAttackPower() const { return attackPower; }
int Character::getCritChance() const { return critChance; }

bool Character::hasUsedSpecial() const { return specialMoveUsed; }
void Character::markSpecialUsed() { specialMoveUsed = true; }

 bool Character::hasUsedHint() const { return hintUsed; }
 void Character::markHintUsed() { hintUsed = true; }

 void Character::gainXP() {
    level++;
        maxHealth += 5;
        health = maxHealth;
        attackPower += 2;
        critChance = min(critChance + 2, 50);
        cout << "-- " << name << " LEVEL UP! (Level " << level << ")\n";
}
bool Character::isDefeated() const {
    return health <= 0;
}

Weapon* Character::getWeapon() const {
    return weapon;
}

void Character::resetHealth() {
    health = maxHealth;
}

std::ostream& operator<<(std::ostream& os, const Character& c) {
    os << c.name << " HP:" << c.health << "/" << c.maxHealth
       << " ATK:" << c.attackPower
       << " LVL:" << c.level;
    return os;
}
// CRIT
int Character::getCriticalMultiplier() {
    if (rand() % 100 < critChance) {
        std::cout << "-- CRITICAL HIT! -- ";
        return 2;
    }
    return 1;
}

// AI FSM
void Character::AI_Turn(Character& opponent) {

    if (health < maxHealth * 0.40 && opponent.getHealth() > health)
        currentState = AIState::TACTICAL;
    else if (health < maxHealth * 0.5)
        currentState = AIState::DEFENSIVE;
    else
        currentState = AIState::AGGRESSIVE;

    // Special move condition
    if (!specialMoveUsed &&
        (currentState == AIState::TACTICAL ||
         (currentState == AIState::AGGRESSIVE && rand() % 100 < 30))) {
        specialMove(opponent);
        return;
    }

    switch (currentState) {

    case AIState::AGGRESSIVE:
        opponent.takeDamage(attackPower * getCriticalMultiplier());
        std::cout << name << " attacks!\n";
        break;

    case AIState::DEFENSIVE:
        heal(10);
        std::cout << name << " defends!\n";
        break;

    case AIState::TACTICAL:
        opponent.takeDamage((attackPower + 5) * getCriticalMultiplier());
        std::cout << name << " makes a tactical strike!\n";
        break;
    }
}
//  NINJA 

Ninja::Ninja(string n) : Character(n, 120, 15, 10) {
    equipWeapon(new MeleeWeapon("Katana", 25, 1, 3, 5));
}

void Ninja::attack(Character& target) {
    int dmg = getAttackPower() * getCriticalMultiplier();
    cout << getName() << " attacks for " << dmg << " damage!\n";
    target.takeDamage(dmg);
}

void Ninja::showHint(Character& opponent) {
    cout << opponent.getName() << " HP: " << opponent.getHealth() << "\n";
}

void Ninja::specialMove(Character& target) {
    if (hasUsedSpecial()) return;

    int dmg = getAttackPower() * 2 * getCriticalMultiplier();
    cout << getName() << " uses WHIRLWIND for " << dmg << " damage!\n";
    target.takeDamage(dmg);
    markSpecialUsed();
}

//  PHANTOM 

Phantom::Phantom(string n) : Character(n, 90, 20, 15) {
    equipWeapon(new RangedWeapon("Dark Staff", 22, 3, 4, 6, 6));
}

void Phantom::attack(Character& target) {
    int dmg = getAttackPower() * getCriticalMultiplier();
    cout << getName() << " casts fireball for " << dmg << "\n";
    target.takeDamage(dmg);
}

void Phantom::showHint(Character& opponent) {
    cout << opponent.getName() << " HP: " << opponent.getHealth() << "\n";
}

void Phantom::specialMove(Character& target) {
    if (hasUsedSpecial()) return;

    int dmg = getAttackPower() * 2 * getCriticalMultiplier();
    cout << getName() << " uses METEOR SHOWER for " << dmg << "\n";
    target.takeDamage(dmg);
    markSpecialUsed();
}

// DEAD EYE 

Deadeye::Deadeye(string n) : Character(n, 100, 18, 20) {
    equipWeapon(new RangedWeapon("Crossbow", 20, 5, 3, 4, 4));
}

void Deadeye::attack(Character& target) {
    int dmg = getAttackPower() * getCriticalMultiplier();
    cout << getName() << " shoots arrow for " << dmg << "\n";
    target.takeDamage(dmg);
}

void Deadeye::showHint(Character& opponent) {
    cout << opponent.getName() << " HP: " << opponent.getHealth() << "\n";
}

void Deadeye::specialMove(Character& target) {
    if (hasUsedSpecial()) return;

    int dmg = getAttackPower() * 2 * getCriticalMultiplier();
    cout << getName() << " uses RAIN OF ARROWS for " << dmg << "\n";
    target.takeDamage(dmg);
    markSpecialUsed();
}

// LVL3 HELM

Lvl3Helm::Lvl3Helm(string n) : Character(n, 80, 22, 25) {
    equipWeapon(new MeleeWeapon("Holy Blade", 26, 1, 5, 4));
}

void Lvl3Helm::attack(Character& target) {
    int dmg = getAttackPower() * getCriticalMultiplier();
    cout << getName() << " slashes for " << dmg << "\n";
    target.takeDamage(dmg);
}

void Lvl3Helm::showHint(Character& opponent) {
    cout << opponent.getName() << " HP: " << opponent.getHealth() << "\n";
}

void Lvl3Helm::specialMove(Character& target) {
    if (hasUsedSpecial()) return;

    int dmg = getAttackPower() * 2 * getCriticalMultiplier();
    cout << getName() << " uses HOLY STRIKE!\n";
    target.takeDamage(dmg);
    heal(dmg / 2);
    markSpecialUsed();
}

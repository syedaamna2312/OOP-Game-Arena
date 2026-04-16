#ifndef CHARACTER_FACTORY_H
#define CHARACTER_FACTORY_H

#include <string>
#include "Character.h"

class CharacterFactory {
public:
    static Character* CreateCharacter(std::string &playerName);
    static Character* CreateAICharacter();
};

#endif
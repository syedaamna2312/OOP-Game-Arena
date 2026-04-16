#include "Factory.h"
#include <limits>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <cstdlib>

#include "Character.h"


using namespace std;

// ================= HUMAN CHARACTER CREATION =================
Character* CharacterFactory::CreateCharacter(string &playerName) {
    string choice;
    Character* character = nullptr;

    while (true) {
        cout << "Choose your character (Ninja/Phantom/Deadeye/Lvl3Helm): ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, choice);

        transform(choice.begin(), choice.end(), choice.begin(), ::tolower);

        try {
            if (choice == "ninja") {
                character = new Ninja(playerName);
            }
            else if (choice == "phantom") {
                character = new Phantom(playerName);
            }
            else if (choice == "deadeye") {
                character = new Deadeye(playerName);
            }
            else if (choice == "lvl3helm") {
                character = new Lvl3Helm(playerName);
            }
            else {
                throw invalid_argument(
                    "Invalid character type. Choose Ninja, Phantom, Deadeye, or Lvl3Helm."
                );
            }

            break;
        }
        catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << endl;
        }
        catch (const bad_alloc&) {
            cout << "Memory allocation failed!\n";
            return nullptr;
        }
    }

    return character;
}

// ================= AI CHARACTER CREATION =================
Character* CharacterFactory::CreateAICharacter() {
    int choice = rand() % 4 + 1;

    switch (choice) {
        case 1:
            return new Ninja("Computer Ninja");
        case 2:
            return new Phantom("Computer Phantom");
        case 3:
            return new Deadeye("Computer Deadeye");
        case 4:
            return new Lvl3Helm("Computer Lvl3Helm");
        default:
            return new Lvl3Helm("Computer Lvl3Helm");
    }
}
#include "Game.h"
#include "Factory.h"
#include "Utils.h"
#include "Character.h"
#include "Leaderboard.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

using namespace std;

// ========================= BATTLE SYSTEM =========================
void battle(Character& p1, Character& p2, Leaderboard &lb, int isPvP) {
    int round = 1;

    cout << "\n=== BATTLE START ===\n"
         << p1.getName() << "\nvs\n"
         << p2.getName() << "\n\n";

    sleep_ms(1000);

    while (!p1.isDefeated() && !p2.isDefeated()) {

        cout << "\nROUND " << round << ":\n";

        // ================= PLAYER 1 TURN =================
        bool turnComplete = false;

        do {
            cout << p1.getName() << "'s turn:\n"
                 << "1. Attack\n"
                 << "2. Defend\n";

            int menuNum = 3;

            if (!p1.hasUsedSpecial())
                cout << menuNum++ << ". Special Move\n";

            cout << menuNum++ << ". Use Weapon\n";

            if (!p1.hasUsedHint())
                cout << menuNum << ". Show Hint\n";

            int maxChoice = menuNum;
            if (p1.hasUsedHint()) maxChoice--;

            int choice = getValidInput("Choose: ", 1, maxChoice);

            int optionIndex = 1;

            if (choice == optionIndex++) {
                p1.attack(p2);
                turnComplete = true;
            }
            else if (choice == optionIndex++) {
                int healAmount = 5 + rand() % 6;
                p1.heal(healAmount);
                cout << p1.getName() << " defends (+" << healAmount << " HP)\n";
                turnComplete = true;
            }
            else if (!p1.hasUsedSpecial() && choice == optionIndex++) {
                p1.specialMove(p2);
                turnComplete = true;
            }
            else if (choice == optionIndex++) {
                Weapon* wp = p1.getWeapon();
                if (wp) wp->use(p2);
                else cout << "No weapon equipped!\n";
                turnComplete = true;
            }
            else if (!p1.hasUsedHint() && choice == optionIndex) {
                p1.showHint(p2);
                p1.markHintUsed();
            }

        } while (!turnComplete);

        // ================= CHECK P2 DEFEAT =================
        if (p2.isDefeated()) {
            cout << p2.getName() << " defeated! "
                 << p1.getName() << " wins!\n";

            p1.gainXP();
            lb.update(p1.getName());
            break;
        }

        // ================= PLAYER 2 / AI TURN =================
        if (isPvP) {

            bool turnComplete = false;

            do {
                cout << p2.getName() << "'s turn:\n"
                     << "1. Attack\n"
                     << "2. Defend\n";

                int menuNum = 3;

                if (!p2.hasUsedSpecial())
                    cout << menuNum++ << ". Special Move\n";

                cout << menuNum++ << ". Use Weapon\n";

                if (!p2.hasUsedHint())
                    cout << menuNum << ". Show Hint\n";

                int maxChoice = menuNum;
                if (p2.hasUsedHint()) maxChoice--;

                int choice = getValidInput("Choose: ", 1, maxChoice);

                int optionIndex = 1;

                if (choice == optionIndex++) {
                    p2.attack(p1);
                    turnComplete = true;
                }
                else if (choice == optionIndex++) {
                    int healAmount = 5 + rand() % 6;
                    p2.heal(healAmount);
                    cout << p2.getName() << " defends (+" << healAmount << " HP)\n";
                    turnComplete = true;
                }
                else if (!p2.hasUsedSpecial() && choice == optionIndex++) {
                    p2.specialMove(p1);
                    turnComplete = true;
                }
                else if (choice == optionIndex++) {
                    Weapon* wp = p2.getWeapon();
                    if (wp) wp->use(p1);
                    else cout << "No weapon equipped!\n";
                    turnComplete = true;
                }
                else if (!p2.hasUsedHint() && choice == optionIndex) {
                    p2.showHint(p1);
                    p2.markHintUsed();
                }

            } while (!turnComplete);

        } else {
            p2.AI_Turn(p1);
        }

        // ================= CHECK P1 DEFEAT =================
        if (p1.isDefeated()) {
            cout << p1.getName() << " defeated! "
                 << p2.getName() << " wins!\n";

            p2.gainXP();
            lb.update(p2.getName());
            break;
        }

        // ================= STATUS =================
        cout << "\nStatus:\n"
             << p1 << "\n"
             << p2 << "\n";

        sleep_ms(1000);
        round++;
    }
}
// ========================= PvC MODE =========================
void playPvC(Leaderboard &lb) {
    string name;
    char choice;

    cout << "Enter your name: ";
    cin >> name;

    Character* player = CharacterFactory::CreateCharacter(name);
    Character* computer = CharacterFactory::CreateAICharacter();

    sleep_ms(5000);
    system("cls");

    do {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        battle(*player, *computer, lb, 0);

        player->resetHealth();
        computer->resetHealth();

        cout << "\nPlay again (same stats)? (y/n): ";

        while (true) {
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter (y/n): ";
                continue;
            }

            if (choice == 'y' || choice == 'Y' ||
                choice == 'n' || choice == 'N') {

                if (choice == 'y' || choice == 'Y')
                    cout << "\nNEW BATTLE STARTED\n";

                break;
            }

            cout << "Invalid input! Enter (y/n): ";
        }

    } while (choice == 'y' || choice == 'Y');

    delete player;
    delete computer;
}

// ========================= PvP MODE =========================
void playPvP(Leaderboard &lb) {
    string name1, name2;
    char choice;

    cout << "Player 1, enter your name: ";
    cin >> name1;

    Character* player1 = CharacterFactory::CreateCharacter(name1);

    if (!player1) return;

    cout << "Player 2, enter your name: ";
    cin >> name2;

    Character* player2 = CharacterFactory::CreateCharacter(name2);

    if (!player2) {
        delete player1;
        return;
    }

    sleep_ms(5000);
    system("cls");

    do {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        battle(*player1, *player2, lb, 1);

        player1->resetHealth();
        player2->resetHealth();

        cout << "\nPlay again (same stats)? (y/n): ";

        while (true) {
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter (y/n): ";
                continue;
            }

            if (choice == 'y' || choice == 'Y' ||
                choice == 'n' || choice == 'N') {

                if (choice == 'y' || choice == 'Y')
                    cout << "\nNEW BATTLE STARTED\n";

                break;
            }

            cout << "Invalid input! Enter (y/n): ";
        }

    } while (choice == 'y' || choice == 'Y');

    delete player1;
    delete player2;
}

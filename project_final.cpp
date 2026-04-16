// A special move for each character is added that can be used only for 1 time
// finite state machine logic is used in computer's turn to make computer more competitive
#
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
using namespace std;

// Template Function for Input Validation
template <typename T>
T getValidInput(string prompt, T minVal, T maxVal) {
    T value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid value between " << minVal << " and " << maxVal << ".\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Short Sleep Function
void sleep(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}
// FSM AI Lofic
enum class AIState {
    AGGRESSIVE,
    DEFENSIVE,
    TACTICAL
};

class Character; // Forward declaration
class Leaderboard;
class Weapon {
protected:
    string name;
    int damage;
    int range;
    int weight;
public:
    Weapon(string n, int d, int r, int w) : name(n), damage(d), range(r), weight(w) {}
    virtual void use(Character& target) = 0;

};

class MeleeWeapon : public Weapon {
    int swingSpeed;
public:
    MeleeWeapon(string n, int d, int r, int w, int speed)
        : Weapon(n, d, r, w), swingSpeed(speed) {}

    void use(Character& target) override;
    
};

class RangedWeapon : public Weapon {
    int ammo;
    int maxAmmo;
public:
    RangedWeapon(string n, int d, int r, int w, int a, int mA)
        : Weapon(n, d, r, w), ammo(a), maxAmmo(mA) {}

    void use(Character& target) override;
   
};


class Character {
private:
	
	Weapon* weapon;
    string name;
    int health, maxHealth, attackPower, level, critChance;
    AIState currentState;
    bool specialMoveUsed; // To track if special move has been used
    bool hintUsed;

public:
    Character(string n, int h, int a, int c)
        : name(n), maxHealth(h), health(h), attackPower(a), critChance(c), 
          level(1), currentState(AIState::AGGRESSIVE), specialMoveUsed(false),hintUsed(false) ,weapon(nullptr) {}

    virtual void attack(Character& target) = 0; // pure virtual function for attack
    virtual void specialMove(Character& target) = 0; // Pure virtual function for special move
    virtual void showHint(Character& opponent) = 0;
   public:
    string getName() const { return name; }

    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getAttackPower() const { return attackPower; }
    int getLevel() const { return level; }
    int getCritChance() const { return critChance; }

    bool hasUsedSpecial() const { return specialMoveUsed; }
    bool hasUsedHint() const { return hintUsed; }

    void markHintUsed() { hintUsed = true; }
    void markSpecialUsed() { specialMoveUsed = true; }

    void takeDamage(int dmg) {
        health = max(0, health - dmg);
    }

    void heal(int amount) {
        health = min(maxHealth, health + amount);
    }
   

    void equipWeapon(Weapon* w)
	{ 
	 if (weapon) delete weapon;
		weapon = w;
	};
    Weapon* getWeapon() {
    return weapon;
}

    bool isDefeated() { return health <= 0; }

    int getCriticalMultiplier() {
        if (rand() % 100 < critChance) { 
            cout << "-- CRITICAL HIT (x2)!-- ";
            return 2;
        }
        return 1;
    }
    
    void gainXP() {
        level++;
        maxHealth += 5;
        health = maxHealth;
        attackPower += 2;
        critChance = min(critChance + 2, 50);
        cout << "-- " << name << " LEVEL UP! (Level " << level << ")\n";
    }

    void resetHealth() { 
        health = maxHealth; 
        specialMoveUsed = false; // Reset special move for new battle
        hintUsed=false;
    }
    
    void AI_Turn(Character &opponent) {
    	    // if health is lower than 40% and opponent health is greater than computers's health
        if (health < maxHealth * 0.40 && opponent.health > health) {
            currentState = AIState::TACTICAL;
        } else if (health < maxHealth * 0.5) {
        	// if health is lower than 50% 
            currentState = AIState::DEFENSIVE;
        } else {
            currentState = AIState::AGGRESSIVE;
        }
        
        // Check if special move should be used (only once per battle)
    if (!specialMoveUsed && (currentState == AIState::TACTICAL || 
                           (currentState == AIState::AGGRESSIVE && rand() % 100 < 30) ||
                           (currentState == AIState::DEFENSIVE && health < maxHealth * 0.3))) {
        specialMove(opponent);
        return;
    }
        switch(currentState) {
            case AIState::AGGRESSIVE:
                if (rand() % 100 < 80) {
                	// 80% attack and 20% defense chances
                    int damage = attackPower * getCriticalMultiplier();
                    opponent.takeDamage(damage);
                    cout << name << " attacks " << opponent.name << " for " << damage << " damage!\n";
                } else {
                    int healAmount = 5 + rand() % 6;
                    health = min(health + healAmount, maxHealth);
                    cout << name << " defends and heals " << healAmount << " HP!\n";
                }
                break;
                
            case AIState::DEFENSIVE:
                if (rand() % 100 < 60) {
                	// 60% defense and 40% attack chances
                    int healAmount = 8 + rand() % 8;
                    health = min(health + healAmount, maxHealth);
                    cout << name << " focuses on defense and heals " << healAmount << " HP!\n";
                } else {
                    int damage = attackPower * getCriticalMultiplier();
                    opponent.takeDamage(damage);
                    cout << name << " counters " << opponent.name << " for " << damage << " damage!\n";
                }
                break;
                
            case AIState::TACTICAL:
                if (rand() % 100 < 70) {
                    // Tactical attack , higher chance to crit
                    int critMultiplier;
                      if (rand() % 100 < critChance + 20) 
                        critMultiplier = 2;
                     else 
                        critMultiplier = 1;
             
                    int damage = attackPower * critMultiplier;
                    if (critMultiplier > 1) cout << "-- TACTICAL CRITICAL HIT! -- ";
                    opponent.takeDamage(damage);
                    cout << name << " makes a tactical strike for " << damage << " damage!\n";
                } else {
                    // Tactical heal 
                    int healAmount = 10 + rand() % 10;
                    health = min(health + healAmount, maxHealth);
                    cout << name << " uses tactical healing for " << healAmount << " HP!\n";
                }
                break;
        }
    }

    friend ostream& operator<<(ostream& os, const Character& c) {
        os << c.name << " [Lvl:" << c.level << " HP:" << c.health << "/" << c.maxHealth
           << " ATK:" << c.attackPower << " Crit:" << c.critChance << "%]";
        return os;
    }

    ~Character() {
    delete weapon;
}
};
void MeleeWeapon::use(Character& target) {
    cout << name << " swings at " << target.getName()<< " with speed " << swingSpeed
         << " for " << damage << " damage.\n";
         target.takeDamage(damage);
    
}

void RangedWeapon::use(Character& target) {
    if (ammo > 0) {
        ammo--;
        cout << name << " (Ranged) shoots " << target.getName()<< " for " << damage << " damage.\n";
        target.takeDamage(damage);
        
    } else {
        cout << name<< " is out of ammo!\n";
    }
}

class Ninja : public Character {
public:
    Ninja(string n) : Character(n, 120, 15, 10) {
    equipWeapon(new MeleeWeapon("Katana", 25, 1, 3, 5));
}


    void attack(Character& target) override {
        int damage = getAttackPower() * getCriticalMultiplier();
        cout << getName() << " swings sword at " << target.getName() << " for " << damage << " damage!\n";
        target.takeDamage(damage);
        sleep(800);
    }
    
    void showHint(Character& opponent) {
    cout << getName() << "\n Hint: " << opponent.getName() << "'s HP: " << opponent.getHealth() << "/" << opponent.getMaxHealth()
         << ", Level: " << opponent.getLevel() << ", Attack Power: " << opponent.getAttackPower()
         << ", Crit Chance: " << opponent.getCritChance() << "%"<<endl;

    if (opponent.getHealth() < getAttackPower() * 2 && !hasUsedSpecial()) {
        cout << "Hint: Use Special Move to potentially defeat " << opponent.getName() << " quickly!";
    } else if (getHealth() < getMaxHealth() * 0.3) {
        cout << "Hint: Your health is low. Consider defending this turn.";
    } else if (rand() % 100 < getCritChance()) {
        cout << "Hint: Your high crit chance makes attacking a good option.";
    } else {
        cout << "Hint: Use your weapon or regular attack to maintain pressure.";
    }
}    

    void specialMove(Character& target) override {
        if (hasUsedSpecial()) {
            cout << getName() << " has already used their special move this battle!\n";
            return;
        }
        
        
        cout << getName() << " uses WHIRLWIND ATTACK!\n";
        int damage = (getAttackPower() * 2) * getCriticalMultiplier();
        target.takeDamage(damage);
        cout << "A spinning attack hits " << target.getName() << " for " << damage << " damage!\n";
        markSpecialUsed();
        sleep(1000);
    }
};

class Phantom : public Character {
public:
    Phantom(string n) : Character(n, 90, 20, 15) {
        equipWeapon(new RangedWeapon("Dark Staff", 22, 3, 4, 6, 6));
    }

    void attack(Character& target) override {
        int damage = getAttackPower() * getCriticalMultiplier();
        cout << getName() << " casts fireball at " << target.getName()
             << " for " << damage << " damage!\n";
        target.takeDamage(damage);
        sleep(800);
    }

    void showHint(Character& opponent) {
        cout << getName() << "\nHint: " << opponent.getName()
             << "'s HP: " << opponent.getHealth() << "/" << opponent.getMaxHealth()
             << ", Level: " << opponent.getLevel()
             << ", Attack Power: " << opponent.getAttackPower()
             << ", Crit Chance: " << opponent.getCritChance() << "%\n";

        if (opponent.getHealth() < getAttackPower() * 2 && !hasUsedSpecial()) {
            cout << "Hint: Use Special Move to potentially defeat "
                 << opponent.getName() << " quickly!\n";
        } else if (getHealth() < getMaxHealth() * 0.3) {
            cout << "Hint: Your health is low. Consider defending this turn.\n";
        } else if (rand() % 100 < getCritChance()) {
            cout << "Hint: Your high crit chance makes attacking a good option.\n";
        } else {
            cout << "Hint: Use your weapon or regular attack to maintain pressure.\n";
        }
    }

    void specialMove(Character& target) override {
        if (hasUsedSpecial()) {
            cout << getName() << " has already used their special move this battle!\n";
            return;
        }

        cout << getName() << " casts METEOR SHOWER!\n";
        int damage = (getAttackPower() * 2) * getCriticalMultiplier();

        target.takeDamage(damage);

        cout << "Massive meteors rain down on " << target.getName()
             << " for " << damage << " damage!\n";

        markSpecialUsed();
        sleep(1000);
    }
};

class Deadeye : public Character {
public:
    Deadeye(string n) : Character(n, 100, 18, 20) {
        equipWeapon(new RangedWeapon("Crossbow", 20, 5, 3, 4, 4));
    }

    void attack(Character& target) override {
        int damage = getAttackPower() * getCriticalMultiplier();
        cout << getName() << " shoots an arrow at " << target.getName()
             << " for " << damage << " damage!\n";

        target.takeDamage(damage);
        sleep(800);
    }

    void showHint(Character& opponent) {
        cout << getName() << "\nHint: " << opponent.getName()
             << "'s HP: " << opponent.getHealth() << "/" << opponent.getMaxHealth()
             << ", Level: " << opponent.getLevel()
             << ", Attack Power: " << opponent.getAttackPower()
             << ", Crit Chance: " << opponent.getCritChance() << "%\n";

        if (opponent.getHealth() < getAttackPower() * 2 && !hasUsedSpecial()) {
            cout << "Hint: Use Special Move to potentially defeat "
                 << opponent.getName() << " quickly!\n";
        } else if (getHealth() < getMaxHealth() * 0.3) {
            cout << "Hint: Your health is low. Consider defending this turn.\n";
        } else if (rand() % 100 < getCritChance()) {
            cout << "Hint: Your high crit chance makes attacking a good option.\n";
        } else {
            cout << "Hint: Use your weapon or regular attack to maintain pressure.\n";
        }
    }

    void specialMove(Character& target) override {
        if (hasUsedSpecial()) {
            cout << getName() << " has already used their special move this battle!\n";
            return;
        }

        cout << getName() << " uses RAIN OF ARROWS!\n";
        int damage = (getAttackPower() * 2) * getCriticalMultiplier();

        target.takeDamage(damage);

        cout << "A barrage of arrows hits " << target.getName()
             << " for " << damage << " damage!\n";

        markSpecialUsed();
        sleep(1000);
    }
};

class Lvl3Helm : public Character {
public:
    Lvl3Helm(string n) : Character(n, 80, 22, 25) {
        equipWeapon(new MeleeWeapon("Holy Blade", 26, 1, 5, 4));
    }

    void attack(Character& target) override {
        int damage = getAttackPower() * getCriticalMultiplier();

        cout << getName() << " slashes " << target.getName()
             << " for " << damage << " damage!\n";

        target.takeDamage(damage);
        sleep(800);
    }

    void showHint(Character& opponent) {
        cout << getName() << "\nHint: " << opponent.getName()
             << "'s HP: " << opponent.getHealth() << "/" << opponent.getMaxHealth()
             << ", Level: " << opponent.getLevel()
             << ", Attack Power: " << opponent.getAttackPower()
             << ", Crit Chance: " << opponent.getCritChance() << "%\n";

        if (opponent.getHealth() < getAttackPower() * 2 && !hasUsedSpecial()) {
            cout << "Hint: Use Special Move to potentially defeat "
                 << opponent.getName() << " quickly!\n";
        } else if (getHealth() < getMaxHealth() * 0.3) {
            cout << "Hint: Your health is low. Consider defending this turn.\n";
        } else if (rand() % 100 < getCritChance()) {
            cout << "Hint: Your high crit chance makes attacking a good option.\n";
        } else {
            cout << "Hint: Use your weapon or regular attack to maintain pressure.\n";
        }
    }

    void specialMove(Character& target) override {
        if (hasUsedSpecial()) {
            cout << getName() << " has already used their special move this battle!\n";
            return;
        }

        cout << getName() << " performs HOLY STRIKE!\n";

        int damage = (getAttackPower() * 2) * getCriticalMultiplier();

        target.takeDamage(damage);
        heal(damage / 2);  // ✅ FIXED (no direct health access)

        cout << "A divine strike hits " << target.getName()
             << " for " << damage
             << " damage and heals " << getName()
             << " for " << (damage / 2) << " HP!\n";

        markSpecialUsed();
        sleep(1000);
    }
};


class PlayerRecord {
private:
    string name;
    int wins;

public:
    PlayerRecord(const string& name, int wins = 0)
        : name(name), wins(wins) {}

    string getName() const { return name; }
    int getWins() const { return wins; }
    void incrementWins() { wins++; }

    // Comparison operator for sorting (descending by wins)
    bool operator<(const PlayerRecord& other) const {
        return wins > other.wins;
    }
};
class Leaderboard {
private:
      vector<PlayerRecord> leaderboard;


    void loadLeaderboard() {
        leaderboard.clear();
        ifstream file("leaderboard.txt");
        if (!file) {
            // Create the file if it doesn't exist
            ofstream createFile("leaderboard.txt");
            createFile.close();
            return;
        }

        string name;
        int wins;
        while (file >> name >> wins) {
            // Convert name to lowercase for case-insensitive comparison
            transform(name.begin(), name.end(), name.begin(), ::tolower);
            leaderboard.push_back({name, wins});
        }
        file.close();
    }

    void saveLeaderboard() {
        ofstream file("leaderboard.txt");
        if (!file) {
            cerr << "Error: Could not save leaderboard!\n";
            return;
        }
        
        for (const auto &player : leaderboard) {
            file << player.getName() << " " << player.getWins() << endl;
        }
        file.close();
    }

public:
    Leaderboard() {
        loadLeaderboard();
    }

    void update(string winnerName) {
        // Convert to lowercase for case-insensitive comparison
        transform(winnerName.begin(), winnerName.end(), winnerName.begin(), ::tolower);
        
        bool found = false;
        for (auto &player : leaderboard) {
            if (player.getName() == winnerName) {
                player.incrementWins();
                found = true;
                break;
            }
        }
        if (!found) {
            leaderboard.push_back({winnerName, 1});
        }
        sort(leaderboard.begin(), leaderboard.end());
        saveLeaderboard();
    }

    void display() {
        if (leaderboard.empty()) {
            cout << "\nLeaderboard is currently empty.\n";
            return;
        }

        cout << "\n===== LEADERBOARD =====\n";
        int rank = 1;
        for (const auto &player : leaderboard) {
            string position;
            if (rank == 1) position = "1st";
            else if (rank == 2) position = "2nd";
            else if (rank == 3) position = "3rd";
            else position = to_string(rank) + "th";
            
            // Capitalize first letter of name for display
            string displayName = player.getName();
            if (!displayName.empty()) {
                displayName[0] = toupper(displayName[0]);
            }
            
            cout << position << " - " << displayName << " (" << player.getWins() << " Wins)\n";
            if (rank++ >= 10) break; // Limit to top 10
        }
    }

    void reset() {
        char confirm;
        cout << "Are you sure you want to reset the leaderboard? (y/n): ";
        cin >> confirm;
        if (confirm == 'y' || confirm == 'Y') {
            leaderboard.clear();
            saveLeaderboard();
            cout << "Leaderboard has been reset!\n";
        } else {
            cout << "Leaderboard reset cancelled.\n";
        }
    }
};

void battle(Character& p1, Character& p2, Leaderboard &lb, int isPvP) {
    int round = 1;
    cout << "\n=== BATTLE START ===\n" << p1.getName() << "\nvs\n" << p2.getName() << "\n\n";
    sleep(1000);

    while (!p1.isDefeated() && !p2.isDefeated()) {
        cout << "\nROUND " << round << ":\n";
        bool TurnComplete=false;
    do{
        cout << p1.getName()<< "'s turn:\n"
          << "1. Attack\n"
          << "2. Defend\n";
         int menuNum = 3;
    if (!p1.hasUsedSpecial()) {
        cout << menuNum++ << ". Special Move\n";
    }
    cout << menuNum++ << ". Use Weapon\n";
     if (!p1.hasUsedHint()) {
    cout << menuNum << ". Show Hint\n";
    }
   int maxChoice = menuNum;
   if (p1.hasUsedHint()) maxChoice--;
   int choice = getValidInput("Choose: ", 1, maxChoice);

    int optionIndex = 1;
    if (choice == optionIndex++) {
    p1.attack(p2);
    TurnComplete=true;
    } else if (choice == optionIndex++) {
    // Defend
    int healAmount = 5 + rand() % 6;
    p1.heal(healAmount);
    cout << p1.getName() << " defends (+" << healAmount << " HP)\n";
    TurnComplete=true;
   } 
   else if (!p1.hasUsedSpecial() && choice == optionIndex++) {
    p1.specialMove(p2);
    TurnComplete=true;
   } else if (choice == optionIndex++) {
    Weapon* wp = p1.getWeapon();
    if (wp) wp->use(p2);
    else cout << "No weapon equipped!\n";
    TurnComplete=true;
   } else if (!p1.hasUsedHint() && choice == optionIndex) {
    p1.showHint(p2);
    p1.markHintUsed();
    //TurnComplete=true;
    //continue;
}
}while(!TurnComplete);
        if (p2.isDefeated()) {
            cout << p2.getName() << " defeated! " << p1.getName() << " wins!\n";
            p1.gainXP();
            lb.update(p1.getName());
           // if (!isPvP) p2.gainXP();
            break;
        }

    if (isPvP) {
    	   bool TurnComplete=false;
    do{
        	cout << p2.getName() << "'s turn:\n"
          	<< "1. Attack\n"
         	<< "2. Defend\n";
         int menuNum = 3;
    		if (!p2.hasUsedSpecial()) {
        		cout << menuNum++ << ". Special Move\n";
    		}
    	cout << menuNum++ << ". Use Weapon\n";
     	if (!p2.hasUsedHint()) {
    		cout << menuNum << ". Show Hint\n";
    		}
   		int maxChoice = menuNum;
   		if (p2.hasUsedHint()) maxChoice--;
   		int choice = getValidInput("Choose: ", 1, maxChoice);
  		 int optionIndex = 1;
    	if (choice == optionIndex++) {
    		p2.attack(p1);
    		TurnComplete=true;
      } else if (choice == optionIndex++) {
    // Defend
    	int healAmount = 5 + rand() % 6;
    	p2.heal(healAmount);
    	cout << p2.getName() << " defends (+" << healAmount << " HP)\n";
    	TurnComplete=true;
   		} else if (!p2.hasUsedSpecial() && choice == optionIndex++) {
    		p2.specialMove(p1);
    		TurnComplete=true;
   		} else if (choice == optionIndex++) {
   		 Weapon* wp = p2.getWeapon();
   		 if (wp) wp->use(p1);
    	else cout << "No weapon equipped!\n";
    	TurnComplete=true;
   	} else if (!p2.hasUsedHint() && choice == optionIndex) {
    	p2.showHint(p1);
    	p2.markHintUsed();
        TurnComplete=true;
    	//continue;
	}

    }while(!TurnComplete); 
}
    
		else {
            p2.AI_Turn(p1);
        }

        if (p1.isDefeated()) {
            cout << p1.getName()<< " defeated! " << p2.getName() << " wins!\n";
            p2.gainXP();
            lb.update(p2.getName());
            break;
        }

        cout << "\nStatus:\n" << p1 << "\n" << p2 << "\n";
        sleep(1000);
        round++;
    }
}
Character* CreateCharacter(string &playerName) {
    string choice;
    Character* character = nullptr;
    
   // cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (true) {
        cout << "Choose your character (Ninja/Phantom/Deadeye/Lvl3Helm): ";
        getline(cin, choice);
        transform(choice.begin(), choice.end(), choice.begin(), ::tolower);

        try {
            if (choice == "ninja") 
                character = new Ninja(playerName);
            else if (choice == "phantom") 
                character = new Phantom(playerName);
            else if (choice == "deadeye") 
                character = new Deadeye(playerName);
            else if (choice == "lvl3helm") 
                character = new Lvl3Helm(playerName);
            else
                throw invalid_argument("Invalid character type. Please choose from: Ninja, Phantom, Deadeye, or Lvl3Helm.");
            break;
            // Valid input; exit loop
        } catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << endl;
        } catch (const bad_alloc&) {
            cout << "Memory allocation failed!\n";
            return nullptr;
        }
    }

    return character;
}



void playPvP(Leaderboard &lb) {
    char choice;
    string name1, name2;

    cout << "Player 1, enter your name: ";
   // cin.ignore(numeric_limits<streamsize>::max(), '\n');
getline(cin, name1);
    Character *player1 = CreateCharacter(name1);
    if (!player1) return;  // Exit if creation failed

    cout << "Player 2, enter your name: ";
   // cin.ignore(numeric_limits<streamsize>::max(), '\n');
getline(cin, name2);
    Character *player2 = CreateCharacter(name2);
    if (!player2) {
        delete player1;  // Cleanup
        return;
    }
    sleep(5);
    system("cls");
     do {
       // cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer before any getline inside battle
        battle(*player1, *player2, lb, 1);
        player1->resetHealth();
        player2->resetHealth();

        cout << "\nDo you want to play the game again (same stats)? (y/n): ";
        while (true) {
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid choice! Enter again (y/n): ";
                continue;
            }

            if (choice == 'y' || choice == 'Y' || choice == 'n' || choice == 'N') {
            		if(choice=='Y'|| choice=='y') cout<<"\nNEW BATTLE STARTED\n";
                break;
            } else {
               // cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid choice! Enter again (y/n): ";
            }
        }

    } while (choice == 'y' || choice == 'Y');


    delete player1;
    delete player2;
}


Character* CreateAICharacter() {
    int choice = rand() % 4 + 1;
    switch(choice) {
        case 1: return new Ninja("Computer Ninja");
        case 2: return new Phantom("Computer Phantom");
        case 3: return new Deadeye("Computer Deadeye");
        case 4: return new Lvl3Helm("Computer Lvl3Helm");
        default: return new Lvl3Helm("Computer Lvl3Helm");
    }
}

void playPvC(Leaderboard &lb) {
    char choice;
    string name;
    cout << "Enter your name:" << endl;
    cin >> name;
     
    Character *player = CreateCharacter(name);
    Character *computer = CreateAICharacter();
    sleep(5);
    system("cls");
   // clears screen visually

    do {
    	cin.ignore(numeric_limits<streamsize>::max(), '\n');
        battle(*player, *computer, lb, 0);
        player->resetHealth();
        computer->resetHealth();
        cout << "\nDo you want to play the game again(same stats)? (y/n): ";
        //cin >> choice;
        //cout << "\nDo you want to play the game again (same stats)? (y/n): ";
        while (true) {
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid choice! Enter again (y/n): ";
                continue;
            }

            if (choice == 'y' || choice == 'Y' || choice == 'n' || choice == 'N') {
            	if(choice=='Y'|| choice=='y') cout<<"\nNEW BATTLE STARTED\n";
                break;
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid choice! Enter again (y/n): ";
            }
        }
        
    } while(choice == 'y' || choice == 'Y');
    
    delete player;
    delete computer;
}

int main() {
    // ios::sync_with_stdio(false);
   cin.tie(nullptr);

   srand(time(0));

    Leaderboard lb;
    cout << "leaderboard initialized";
    int mode;
  
    while (true) {

        cout << "\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "3. View Leaderboard\n";
        cout << "4. Reset Leaderboard\n";
        cout << "5. Exit\n";

        mode = getValidInput("Enter choice: ", 1, 5);
cout << "Before output\n";
        switch (mode) {
            case 1:
                playPvP(lb);
                break;

            case 2:
                playPvC(lb);
                break;

            case 3:
                lb.display();
                break;

            case 4:
                lb.reset();
                break;

            case 5:
                cout << "Thank you for playing!\n";
                return 0;
        }
    }
}

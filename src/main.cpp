#include "Leaderboard.h"
#include "Game.h"
#include "Utils.h"

#include <iostream>
#include <ctime>

using namespace std;

int main() {
    cin.tie(nullptr);

    srand(time(0));

    Leaderboard lb;

    cout << "Leaderboard initialized\n";

    int mode;

    while (true) {
        cout << "\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "3. View Leaderboard\n";
        cout << "4. Reset Leaderboard\n";
        cout << "5. Exit\n";

        mode = getValidInput<int>("Enter choice: ", 1, 5);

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
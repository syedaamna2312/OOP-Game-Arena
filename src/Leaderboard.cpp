#include "Leaderboard.h"

using namespace std;

// ===================== LOAD =====================
void Leaderboard::loadLeaderboard() {
    leaderboard.clear();

    ifstream file("leaderboard.txt");

    if (!file) {
        // Create file if it doesn't exist
        ofstream createFile("leaderboard.txt");
        createFile.close();
        return;
    }

    string name;
    int wins;

    while (file >> name >> wins) {
        transform(name.begin(), name.end(), name.begin(), ::tolower);
        leaderboard.push_back({name, wins});
    }

    file.close();
}

// ===================== SAVE =====================
void Leaderboard::saveLeaderboard() {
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

// ===================== CONSTRUCTOR =====================
Leaderboard::Leaderboard() {
    loadLeaderboard();
}

// ===================== UPDATE =====================
void Leaderboard::update(string winnerName) {
    transform(winnerName.begin(), winnerName.end(),
              winnerName.begin(), ::tolower);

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

// ===================== DISPLAY =====================
void Leaderboard::display() {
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

        string displayName = player.getName();

        if (!displayName.empty()) {
            displayName[0] = toupper(displayName[0]);
        }

        cout << position << " - "
             << displayName
             << " (" << player.getWins() << " Wins)\n";

        if (rank++ >= 10) break;
    }
}

// ===================== RESET =====================
void Leaderboard::reset() {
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
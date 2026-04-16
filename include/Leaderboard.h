#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>

struct PlayerRecord {
    std::string name;
    int wins;

    std::string getName() const { return name; }
    int getWins() const { return wins; }

    void incrementWins() { wins++; }

    bool operator<(const PlayerRecord& other) const {
        return wins > other.wins; // descending sort
    }
};

class Leaderboard {
private:
    std::vector<PlayerRecord> leaderboard;

    void loadLeaderboard();
    void saveLeaderboard();

public:
    Leaderboard();

    void update(std::string winnerName);
    void display();
    void reset();
};

#endif
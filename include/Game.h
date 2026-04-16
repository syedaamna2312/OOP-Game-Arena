#ifndef GAME_H
#define GAME_H

#include "Leaderboard.h"
#include "Character.h"
#include "Weapon.h"

void battle(Character& p1, Character& p2, Leaderboard &lb, int isPvP);

void playPvP(Leaderboard &lb);
void playPvC(Leaderboard &lb);

#endif
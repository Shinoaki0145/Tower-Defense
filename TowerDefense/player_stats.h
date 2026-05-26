#pragma once

#include <string>

#include "UI.h"

using namespace std;

class PlayerStats
{
    string name;
    int money, scores;
public:
    PlayerStats();
    PlayerStats(const string&, int, int);

    int getPlayerMoney();
    int getPlayerScore();
    string getName();

    void setPlayerMoney(int);
    void setPlayerScore(int);
    void setPlayerName(const string&);

    void displayScore();
    void displayMoney();
    void displayName();
    void displayLevel(int);
    void displayStatsBar(const string&);
};
#pragma once

#include "UI.h"
#include "level.h"
#include "utilities.h"

using namespace std;

class Game
{
	static Game* instance;
	Game();

	bool isPlayed;
	bool isExit;
	bool checkExistedName(const string&);
	string selectName(vector<vector<int>>& saved, int highlight);
	bool askToPlayFromStart();
public:
	static Game* getInstance();
	static void removeInstance();

	void displayMenu(int highlight);
	void startGame();
	void displayEnemy();
	void displayTitle();
};
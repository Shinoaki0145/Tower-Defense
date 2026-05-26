#pragma once

#include "console.h"
#include "level.h"
#include "UI.h"
#include "sound.h"

using namespace std;

class Utils
{
	string chooseMap();
public:
	void playNewGame(const string&);
	void loadGame(const string&);
	void showLeaderboard();
	void displayLeaderBoardHeader(bool&);
	void adjustSound();
	bool showExit();

	void drawIconSound();
	void clearChar();
	void displayWin(const string&, const int&);
	void displayLose(const string&, const int&);
};
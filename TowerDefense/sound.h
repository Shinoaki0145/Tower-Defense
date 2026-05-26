#pragma once
#include "console.h"
#include <mmsystem.h>
#include <cstdlib>
#include <thread>
#include <fstream>
using namespace std;
#pragma comment(lib, "winmm.lib")

class Sound {
private:
	bool static button;
public:
	bool static getButton();

	void static setButton();

	void static playSoundMenu();
	void static playSoundLeaderboard();
	void static playSoundChooseMap();
	void static playSoundEnter();
	void static playSoundGameOver();
	void static playSoundWinGame();
	void static playSoundEnemy();
	void static playSoundBoss();
	void static playSoundBasicGun();
	void static playSoundExpGun();
	void static playSoundSlowGun();
	void static playSoundPoisonGun();
	void static playSoundDestroyBase();
	void static playSoundCoin();
	void static playSoundMoveButton();
	void static playSoundError();
	void static stopSound(const string&);
};
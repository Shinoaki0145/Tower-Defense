#pragma once

#include <thread>
#include <fstream>

#include "shop.h"
#include "wave.h"
#include "map.h"
#include "tower_manager.h"
#include "player_stats.h"
#include "UI.h"
#include "sound.h"

using namespace std;

class Level
{
    int mtopLeftX, mtopLeftY;
    int nthLevel;
    int nthWave, nWaves;
    PlayerStats pStats;
    Wave wave;
    TManager tm;
    Shop shop;
    Map m;
    bool isStopped, isPaused, isLost, isQuit;

    vector<vector<int>> map_buffer;
    void saveToMapBuffer();
    void drawFromMapBuffer();

    void moveBullet(Tower&, Bullet&, vector<Enemy>&, bool);
    void activateTower(Tower&, vector<Enemy>&);
    void moveEnemy(Enemy&);

    void askToExit();
    void askToSave();

    void listenToKeys();
    void drawLvl();

    void drawWindowPause(int);
    void redrawIconSound();
    void drawWindowConfirm(int);
    void drawWindowQuit(int);
public:
    friend class Utils;

    Level();

    void startPreLvl();
    void startLvl();
    void loadLvl(const string&);
    void updateLvl();
    void pauseLvl();
    void saveLvl();
    void saveLeaderboard();
};
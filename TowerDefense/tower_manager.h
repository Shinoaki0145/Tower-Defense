#pragma once

#include "point.h"
#include "tower.h"
#include "sound.h"
#include "UI.h"

struct TManager
{
    int nTowers;
    vector<Tower> unplaced_towers;
    vector<Tower> placed_towers;
    vector<vector<int>> tower_buffers;

    TManager(int numTowers) : nTowers(numTowers) {}
    TManager() : nTowers(0) {}

    bool checkPlacing(Point pos, const vector<Point>& epath);
    void placeTower(Point pos);
    void moveTower(Point oldPos, Point newPos, const vector<Point>& epath);
    void adjustDirection(Point);
    Direction intToDir(int);
    int sellTower();
};
#pragma once

#include <vector>

#include "point.h"
#include "enemy.h"
#include <string>

class Wave 
{
    int nTypes;
    vector<int> erate;
    vector<Point> epath;
    vector<vector<Point>> path_list;
public:
    Wave();
    ~Wave() {}

    vector<Enemy> totalEnemy;
    int getNoTypes();
    int getNoEnemies();
    vector<int>& getRate();
    vector<Point>& getPath();
    vector<vector<Point>>& getPathList();
    void createPath(const string&);

    Enemy spawnEnemy(int);
    void updateWave();
    void upgradeWave();
};
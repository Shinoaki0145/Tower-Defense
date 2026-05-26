#pragma once

#include <vector>

#include "tower.h"
#include "console.h"
#include "sound.h"

class Shop
{
    vector<Tower> shopTowers;
    vector<int> nTowers;
public:
    int pMoney;
    Shop();
    void showShop(vector<Tower>&);
    void updateShop();
    void buyTower(vector<Tower>&, int);
    void drawShop(vector<vector<int>>& savedShop);
	void showInfo(vector<vector<int>>& savedInfo);
    void drawCursor(int, int);
};
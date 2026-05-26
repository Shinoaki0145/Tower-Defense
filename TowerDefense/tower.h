#pragma once

#include "enemy.h"
#include "bullet.h"
#include "allbullets.h"
#include "point.h"
#include "UI.h"

class Tower
{
    BulletType bType;
    Point position;
    int radius, cost, fireRate;
    Direction direction;
    Enemy* curEnemy;
    bool isShooting;
public:
    Tower();
    Tower(int, int, int, Point, BulletType, Direction);
    ~Tower();

    int getRadius();
    int getCost();
    int getFRate();
    Point getPos();
    BulletType getBulletType();
    Direction getDirection();
    bool getIsShooting();

    void setPos(Point);
    void setDirection(Direction);
    void setIsShooting(bool);
    void resetCurEnemy();

    bool checkInRange();
    bool checkEnemy(vector<Enemy>&);
    void spawnBullet(vector<Bullet>&);


    void drawTower();
};
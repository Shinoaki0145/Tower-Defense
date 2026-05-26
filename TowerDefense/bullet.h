#pragma once

#include <vector>

#include "point.h"
#include "UI.h"

enum BulletType
{
    BNORMAL,
    BEXPLOSIVE,
    BFIRE,
    BSLOW,
};

class Bullet
{
    float speed, dmg;
    int bpos;
    std::vector<Point> bpath;
    int dRow[8] = {-1, -1, 0, 1, 1,  1,  0, -1}; // n, ne, e, se, s, sw, w, nw
    int dCol[8] = { 0,  1, 1, 1, 0, -1, -1, -1};
public:
    // Init
    Bullet();
    Bullet(float, float);
    ~Bullet();

    // Getter
    float getSpeed();
    float getDamage();
    int getPosition();
    Point getPointInPath(int);
    int getPathSize();

    // Setter
    void setSpeed(float);
    void setDamage(float);
    void setPos(int);
    void setPath(int, Point, Direction);

    void drawBullet(BulletType, Direction);
};
#pragma once

#include "bullet.h"

class ExpBullet : public Bullet
{
public:
    ExpBullet() : Bullet() {}
    ExpBullet(float speed, float dmg) : Bullet(speed, dmg) {}
    void explode(vector<Bullet>&, Point);
};
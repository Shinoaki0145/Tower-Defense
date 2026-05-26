#pragma once

#include "bullet.h"
#include "enemy.h"

class SlowBullet : public Bullet
{
public:
	SlowBullet() : Bullet() {}
	SlowBullet(float speed, float dmg) : Bullet(speed, dmg) {}
	void slowEnemy(Enemy&);
};
#pragma once

#include "bullet.h"
#include "enemy.h"

class FireBullet : public Bullet
{
public:
	FireBullet() : Bullet() {}
	FireBullet(float speed, float damage) : Bullet(speed, damage) {}
	void burnEnemy(Enemy&);
};
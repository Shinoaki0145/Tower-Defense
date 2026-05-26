#include "firebullet.h"

void FireBullet::burnEnemy(Enemy& e) {
	float burnFactor = 10;
	float burn_dmg = this->getDamage() / burnFactor; // Burned damage = 10% Bullet's damage
	int burn_time = 3;

	if (!e.getIsBurned()) {
		e.setIsBurned(true);

		for (int i = 0; i < burn_time; i++) {
			e.setHP(e.getHP() - burn_dmg);
			Sleep(1000);
		}

		e.setIsBurned(false);
	}
}
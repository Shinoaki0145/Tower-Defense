#include "slowbullet.h"

void SlowBullet::slowEnemy(Enemy& e) {
	float curSpeed = e.getSpeed(); // Starting speed
	float slowFactor = 10.0;
	int slow_time = 2;
	
	// Slow enemy down
	e.setSpeed(curSpeed - slowFactor);
	// Slow time
	Sleep(1000 * slow_time);
	// Reset speed
	e.setSpeed(curSpeed);
}
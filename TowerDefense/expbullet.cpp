#include "expbullet.h"

void ExpBullet::explode(vector<Bullet>& extra, Point cur) {
    Direction dirs[4] = {NORTH, EAST, SOUTH, WEST};

    for (int i = 0; i < 4; i++) {
        Bullet b(1.5 * this->getSpeed(), 0.5 * this->getDamage());
        b.setPath(2, cur, dirs[i]);
        extra.push_back(b);
    }
}
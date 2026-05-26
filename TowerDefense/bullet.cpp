#include "bullet.h"

Bullet::Bullet() {
    speed = 30;
    dmg = 50;
    bpos = 0;
}

Bullet::Bullet(float v0, float dmg0) {
    speed = v0;
    dmg = dmg0;
    bpos = 0;
}

Bullet::~Bullet() {

}

float Bullet::getSpeed() {
    return speed;
}

float Bullet::getDamage() {
    return dmg;
}

int Bullet::getPosition() {
    return bpos;
}

int Bullet::getPathSize() {
    return bpath.size();
}

void Bullet::setSpeed(float val) {
    if (val >= 0)
        speed = val;
    else
        speed = 0;
}

void Bullet::setDamage(float val) {
    if (val >= 0)
        dmg = val;
    else
        dmg = 0;
}

void Bullet::setPos(int i) {
    if (i < 0 || i >= bpath.size())
        return;
    bpos = i;
}

void Bullet::setPath(int radius, Point start, Direction dir)
{
    for (int i = 0; i <= radius; i++)
    {
        bpath.push_back(start);
        start.addX(dCol[dir]);
        start.addY(dRow[dir]);
    }
}

Point Bullet::getPointInPath(int i) {
	if (i > 0 && i < bpath.size())
        return bpath[i];

	return bpath[bpos];
}

void Bullet::drawBullet(BulletType bType, Direction direction) {
	Point p = bpath[bpos];
	int bulletX = p.getX(), bulletY = p.getY();
	string bullet_path = "./data/Gun/";

	if (bType == BNORMAL) {
		bullet_path += "Basic gun/arrow_";
		switch (direction) {
		case NORTH:
			UI::drawBG(bullet_path + "north.png", bulletX, bulletY);
			break;
		case NORTH_EAST:
			UI::drawBG(bullet_path + "north_east.png", bulletX, bulletY);
			break;
		case EAST:
			UI::drawBG(bullet_path + "east.png", bulletX, bulletY);
			break;
		case SOUTH_EAST:
			UI::drawBG(bullet_path + "south_east.png", bulletX, bulletY);
			break;
		case SOUTH:
			UI::drawBG(bullet_path + "south.png", bulletX, bulletY);
			break;
		case SOUTH_WEST:
			UI::drawBG(bullet_path + "south_west.png", bulletX, bulletY);
			break;
		case WEST:
			UI::drawBG(bullet_path + "west.png", bulletX, bulletY);
			break;
		case NORTH_WEST:
			UI::drawBG(bullet_path + "north_west.png", bulletX, bulletY);
			break;

		default:
			break;
		}
	}
	else if (bType == BEXPLOSIVE) {
		bullet_path += "Exp gun/electric_";
		switch (direction) {
		case NORTH:
		case NORTH_EAST:
		case EAST:
		case SOUTH_EAST:
			UI::drawBG(bullet_path + "east.png", bulletX, bulletY);
			break;
		case SOUTH:
		case SOUTH_WEST:
		case WEST:
		case NORTH_WEST:
			UI::drawBG(bullet_path + "west.png", bulletX, bulletY);
			break;

		default:
			break;
		}
	}
	else if (bType == BFIRE) {
		bullet_path += "Poison gun/poison_bullet.png";
		UI::drawBG(bullet_path, bulletX, bulletY);
	}
	else if (bType == BSLOW) {
		bullet_path += "Slow gun/slow_bullet.png";
		UI::drawBG(bullet_path, bulletX, bulletY);
	}
}
#include "tower.h"

Tower::Tower() {
	radius = cost = fireRate = 0;
	position = { 0,0 };
	bType = BNORMAL;
	direction = NORTH;
	curEnemy = NULL;
	isShooting = false;
}

Tower::Tower(int rad, int cst, int rate, Point pos, BulletType type, Direction direct) {
	radius = rad;
	cost = cst;
	fireRate = rate;
	position = pos;
	bType = type;
	direction = direct;
	curEnemy = NULL;
	isShooting = false;
}

Tower::~Tower() {}

int Tower::getRadius(){
	return radius;
}

int Tower::getCost(){
	return cost;
}

int Tower::getFRate(){
	return fireRate;
}

Point Tower::getPos(){
	return position;
}

BulletType Tower::getBulletType() {
	return bType;
}

Direction Tower::getDirection() {
	return direction;
}

bool Tower::getIsShooting() {
	return isShooting;
}

void Tower::setPos(Point npos){
	position = npos;
}

void Tower::setDirection(Direction ndirect)
{
	direction = ndirect;
}

void Tower::setIsShooting(bool flag) {
	isShooting = flag;
}

void Tower::resetCurEnemy() {
	curEnemy = NULL;
}

bool Tower::checkInRange()
{
	if (curEnemy == NULL)
		return false;
	Point targetPos = curEnemy->getPos();
	int dx = targetPos.getX() - position.getX();
	int dy = targetPos.getY() - position.getY();
	return (dx * dx + dy * dy) <= (radius * radius); // Distance between tower and enemy
}

bool Tower::checkEnemy(vector<Enemy>& totalEnemy){
	// check if enemy is available within range
	if (curEnemy != NULL && curEnemy->isAlive() && checkInRange())
		return true;
	// Check if enemy spawns within range
	for (int i = 0; i < totalEnemy.size(); ++i)
	{
		curEnemy = &totalEnemy[i];
		if (curEnemy->isAlive() && checkInRange())
			return true;
	}
	curEnemy = NULL; // No enemy on sight
	return false;

}

void Tower::spawnBullet(vector<Bullet>& bullets) {
	// Spawn bullet and set path for bullet
	Bullet curBullet;
	curBullet.setPath(radius, position, direction); // Set path with diretion of tower, starting from tower's position
	// Add bullet
	bullets.push_back(curBullet);
}

void Tower::drawTower() {
	int towerX = position.getX(), towerY = position.getY();
	string tower_path = "./data/Gun/";

	if (bType == BNORMAL) {
		tower_path += "Basic gun/tower_arrow_";
		switch (direction) {
			case NORTH:
				UI::drawBG(tower_path + "north.png", towerX, towerY);
				break;
			case NORTH_EAST:
				UI::drawBG(tower_path + "north_east.png", towerX, towerY);
				break;
			case EAST:
				UI::drawBG(tower_path + "east.png", towerX, towerY);
				break;
			case SOUTH_EAST:
				UI::drawBG(tower_path + "south_east.png", towerX, towerY);
				break;
			case SOUTH:
				UI::drawBG(tower_path + "south.png", towerX, towerY);
				break;
			case SOUTH_WEST:
				UI::drawBG(tower_path + "south_west.png", towerX, towerY);
				break;
			case WEST:
				UI::drawBG(tower_path + "west.png", towerX, towerY);
				break;
			case NORTH_WEST:
				UI::drawBG(tower_path + "north_west.png", towerX, towerY);
				break;

			default:
				break;
		}
	}
	else if (bType == BEXPLOSIVE) {
		tower_path += "Exp gun/zeus_";
		switch (direction) {
			case NORTH:
				UI::drawBG(tower_path + "north.png", towerX, towerY);
				break;
			case NORTH_EAST:
				UI::drawBG(tower_path + "north_east.png", towerX, towerY);
				break;
			case EAST:
				UI::drawBG(tower_path + "east.png", towerX, towerY);
				break;
			case SOUTH_EAST:
				UI::drawBG(tower_path + "south_east.png", towerX, towerY);
				break;
			case SOUTH:
				UI::drawBG(tower_path + "south.png", towerX, towerY);
				break;
			case SOUTH_WEST:
				UI::drawBG(tower_path + "south_west.png", towerX, towerY);
				break;
			case WEST:
				UI::drawBG(tower_path + "west.png", towerX, towerY);
				break;
			case NORTH_WEST:
				UI::drawBG(tower_path + "north_west.png", towerX, towerY);
				break;

			default:
				break;
		}
	}
	else if (bType == BFIRE) {
		tower_path += "Poison gun/poison_gun_";
		switch (direction) {
			case NORTH:
				UI::drawBG(tower_path + "north.png", towerX, towerY);
				break;
			case NORTH_EAST:
				UI::drawBG(tower_path + "north_east.png", towerX, towerY);
				break;
			case EAST:
				UI::drawBG(tower_path + "east.png", towerX, towerY);
				break;
			case SOUTH_EAST:
				UI::drawBG(tower_path + "south_east.png", towerX, towerY);
				break;
			case SOUTH:
				UI::drawBG(tower_path + "south.png", towerX, towerY);
				break;
			case SOUTH_WEST:
				UI::drawBG(tower_path + "south_west.png", towerX, towerY);
				break;
			case WEST:
				UI::drawBG(tower_path + "west.png", towerX, towerY);
				break;
			case NORTH_WEST:
				UI::drawBG(tower_path + "north_west.png", towerX, towerY);
				break;

			default:
				break;
		}
	}
	else if (bType == BSLOW) {
		tower_path += "Slow gun/slow_gun_";
		switch (direction) {
			case NORTH:
				UI::drawBG(tower_path + "north.png", towerX, towerY);
				break;
			case NORTH_EAST:
				UI::drawBG(tower_path + "north_east.png", towerX, towerY);
				break;
			case EAST:
				UI::drawBG(tower_path + "east.png", towerX, towerY);
				break;
			case SOUTH_EAST:
				UI::drawBG(tower_path + "south_east.png", towerX, towerY);
				break;
			case SOUTH:
				UI::drawBG(tower_path + "south.png", towerX, towerY);
				break;
			case SOUTH_WEST:
				UI::drawBG(tower_path + "south_west.png", towerX, towerY);
				break;
			case WEST:
				UI::drawBG(tower_path + "west.png", towerX, towerY);
				break;
			case NORTH_WEST:
				UI::drawBG(tower_path + "north_west.png", towerX, towerY);
				break;

			default:
				break;
		}
	}

	Console::printScreen();
}
#include "homebase.h"

HomeBase::HomeBase() {
	hp = 3;
}

int HomeBase::getHomeHealth() {
	return hp;
}

void HomeBase::setPos(const Point& p) {
	pos = p;
}

void HomeBase::decreaseHp() {
	if (hp > 0)
		hp--;
}

void HomeBase::drawHome(const string& map) {
	int homeX = pos.getX(), homeY = pos.getY();
	string base_path = "./data/Base/";

	UI::drawBG(base_path + map + "_base.png", homeX, homeY);
}
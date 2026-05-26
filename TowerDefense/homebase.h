#pragma once

#include "healthbar.h"
#include "point.h"
#include "UI.h"

class HomeBase
{
	int hp;
	Point pos;
	HealthBar hpBar;
public:	
	HomeBase();

	int getHomeHealth();

	void setPos(const Point&);
	void decreaseHp();
	void drawHome(const string&);
};
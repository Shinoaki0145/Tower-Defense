#pragma once

#include "point.h"
#include "UI.h"

class HealthBar {
    float maxHealth;
    float curHealth;
    Point position;  // vi tri cua enemy
    int barWidth;    // Do rong cua bang mau tinh theo pixel
    int barHeight;   // Do dai cua bang mau tinh theo pixel

public:
    // Constructor
    HealthBar(float maxHP, Point pos)
        : maxHealth(maxHP), curHealth(maxHP), position(pos), barWidth(50), barHeight(5) {}
    HealthBar() : maxHealth(0), curHealth(0), position({ 0,0 }), barWidth(50), barHeight(5) {}
    void updateHealthBar(float newHP);
    void updatePosition(const Point& newPosition);
    void drawHealthBar();
    ~HealthBar() {}
};

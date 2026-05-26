#pragma once

#include "healthbar.h"
#include "point.h"
#include "UI.h"

enum EnemyType {
    ENORMAL,
    EGOBLIN,
    EBOSS,
    EOTHER1,
    EOTHER2,
    EOTHER3,
    EERROR, // for debugging
};

class Enemy
{
    float health, speed;
    bool isBurned;
    EnemyType etype;
    Point position;
    HealthBar healthBar;
public:
    
    Enemy();
    Enemy(EnemyType, Point);
    ~Enemy() {}
    
    float getHP();
    float getSpeed();
    EnemyType getType();
    Point getPos();
    bool getIsBurned();
    
    bool isAlive();
    
    void setHP(float);
    void setSpeed(float);
    void setType(EnemyType);
    void setPosition(const Point&);
    void setIsBurned(bool);

    static EnemyType IndexToType(int);

    void drawEnemy(const string&);
};
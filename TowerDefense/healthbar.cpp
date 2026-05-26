#include "healthbar.h"

// Update current HP
void HealthBar::updateHealthBar(float newHP)
{
    curHealth = newHP;
    if (curHealth < 0)
        curHealth = 0;
}

// Update position relative to enemy's pos
void HealthBar::updatePosition(const Point& newPosition)
{
    position = newPosition;
}

// Draw health bar for enemy
void HealthBar::drawHealthBar() 
{
    float healthRatio = curHealth / maxHealth;
    // Get healthbar's position
    Point curXY;
    curXY.setX(position.getX());
    curXY.setY(position.getY() - 4); // -4 to set the bar above the enemy
    
    // if else to choose one of 4 images
    string healthbar_path = "./data/Healthbar/";
    if (healthRatio >= 0.75)
    {
        // 75 - 100
        UI::drawBG(healthbar_path + "75-100.png", curXY.getX(), curXY.getY());
    }
    else if (healthRatio >= 0.5)
    {
        // 50 - 75
        UI::drawBG(healthbar_path + "50-75.png", curXY.getX(), curXY.getY());
    }
    else if (healthRatio >= 0.25)
    {
        // 25 - 50
        UI::drawBG(healthbar_path + "25-50.png", curXY.getX(), curXY.getY());
    }
    else
    {
        // 0 - 25
        UI::drawBG(healthbar_path + "0-25.png", curXY.getX(), curXY.getY());
    }

}
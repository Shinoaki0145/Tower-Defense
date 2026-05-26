#include "enemy.h"

Enemy::Enemy() {
    health = speed = 0.0;
    isBurned = false;
    etype = ENORMAL;
    position = { 0, 0 };
}

Enemy::Enemy(EnemyType type, Point start) : Enemy() {
    etype = type;
    position = start;

    switch (etype) {
        case ENORMAL:
        case EOTHER1:
        case EOTHER2:
        case EOTHER3: {
            health = 100;
            speed = 30;
            break;
        }
        case EGOBLIN: {
            health = 80;
            speed = 45;
            break;
        }
        case EBOSS: {
            health = 200;
            speed = 20;
            break;
        }
        default:
            health = speed = 0;
            break;
    }
    healthBar = HealthBar(health, position);
}

float Enemy::getHP() {
    return health;
}

float Enemy::getSpeed() {
    return speed;
}

EnemyType Enemy::getType() {
    return etype;
}

Point Enemy::getPos() {
    return position;
}

bool Enemy::isAlive() {
    return this->getHP() > 0;
}

bool Enemy::getIsBurned() {
    return isBurned;
}

void Enemy::setHP(float val) {
    if (val >= 0)
        health = val;
    else
        health = 0;
    healthBar.updateHealthBar(health);
}

void Enemy::setSpeed(float val) {
    if (val >= 0)
        speed = val;
    else
        speed = 0;
}

void Enemy::setType(EnemyType type) {
    etype = type;
}

void Enemy::setPosition(const Point& cur) {
    position = cur;
    healthBar.updatePosition(position);
}

void Enemy::setIsBurned(bool flag) {
    isBurned = flag;
}

EnemyType Enemy::IndexToType(int i) {
    switch (i) {
        case 0:
            return ENORMAL;
        case 1:
            return EGOBLIN;
        case 2:
            return EBOSS;
        case 3:
            return EOTHER1;
        case 4:     
            return EOTHER2;
        case 5:     
            return EOTHER3;
    }

    return EERROR;
}

void Enemy::drawEnemy(const string& map) {
    int eX = position.getX(), eY = position.getY();

    static int animation_id = 1;

    string enemy_img_path = "./data/Enemy/";
    string version = "_" + to_string(animation_id) + ".png";

    if (map == "leaf") {
        enemy_img_path += "Leaf/";
        switch (etype) {
            case ENORMAL:
                UI::drawBG(enemy_img_path + "Chopper/Chopper" + version, eX, eY);
                break;
            case EGOBLIN:
                UI::drawBG(enemy_img_path + "Franky/Franky" + version, eX, eY);
                break;
            case EBOSS:
                UI::drawBG(enemy_img_path + "Luffy/luffy" + version, eX, eY);
                break;
            case EOTHER1:
                UI::drawBG(enemy_img_path + "Sanji/sanji" + version, eX, eY);
                break;
            case EOTHER2:
                UI::drawBG(enemy_img_path + "Usopp/usopp" + version, eX, eY);
                break;
            case EOTHER3:
                UI::drawBG(enemy_img_path + "Zoro/zoro" + version, eX, eY);
                break;

            default:
                break;
        }
    }
    else if (map == "aqua") {
        enemy_img_path += "Aqua/";
        switch (etype) {
            case ENORMAL:
                UI::drawBG(enemy_img_path + "Bat/bat" + version, eX, eY);
                break;
            case EGOBLIN:
                UI::drawBG(enemy_img_path + "Chicken/chicken" + version, eX, eY);
                break;
            case EBOSS:
                UI::drawBG(enemy_img_path + "Dog/dog" + version, eX, eY);
                break;
            case EOTHER1:
                UI::drawBG(enemy_img_path + "Ghost/ghost" + version, eX, eY);
                break;
            case EOTHER2:
                UI::drawBG(enemy_img_path + "Monster red eyes/monster_red_eye" + version, eX, eY);
                break;
            case EOTHER3:
                UI::drawBG(enemy_img_path + "Snake/snake" + version, eX, eY);
                break;
        }
    }
    else {
        enemy_img_path += "Fire/";
        switch (etype) {
            case ENORMAL:
                UI::drawBG(enemy_img_path + "Assasin/assasin" + version, eX, eY);
                break;
            case EGOBLIN:
                UI::drawBG(enemy_img_path + "Death/death" + version, eX, eY);
                break;
            case EBOSS:
                UI::drawBG(enemy_img_path + "Demon/demon" + version, eX, eY);
                break;
            case EOTHER1:
                UI::drawBG(enemy_img_path + "Knight/knight" + version, eX, eY);
                break;
            case EOTHER2:
                UI::drawBG(enemy_img_path + "Mage/mage" + version, eX, eY);
                break;
            case EOTHER3:
                UI::drawBG(enemy_img_path + "Witch/witch" + version, eX, eY);
                break;
        }
    }

    animation_id++;

    if (animation_id > 2)
        animation_id = 1;

    healthBar.drawHealthBar();
}
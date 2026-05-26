#include "point.h"

Point::Point() {
    x = y = 0;
}

Point::Point(int x0, int y0) {
    x = x0; y = y0;
}

Point::~Point() {

}

int Point::getX() { 
    return x; 
}

int Point::getY() { 
    return y; 
}

void Point::setX(int val) {
    if (val >= 0)
        x = val;
    else 
        x = 0;
}

void Point::setY(int val) {
    if (val >= 0)
        y = val;
    else
        y = 0;
}

void Point::addX(int d) {
    x += d;

    if (x < 0)
        x = 0;
}

void Point::addY(int d) {
    y += d;

    if (y < 0)
        y = 0;
}

bool Point::operator == (Point p) {
    return x == p.x && y == p.y;
}

bool Point::isPointInRect(Point p, int width, int height) {
    return (p.x <= this->x && this->x <= p.x + width) &&
        (p.y <= this->y && this->y <= p.y + height);
}

bool Point::checkRectCollide(Point right1, Point left2, Point right2) {
    if (this->x <= right2.x && right1.x >= left2.x
        && this->y <= right2.y && right1.y >= left2.y)
        return true;
    return false;
}
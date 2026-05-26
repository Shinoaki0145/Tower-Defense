#pragma once

enum Direction
{
    NORTH,
    NORTH_EAST,
    EAST,
    SOUTH_EAST,
    SOUTH,
    SOUTH_WEST,
    WEST,
    NORTH_WEST,
};

class Point
{
    int x, y;
public:
    Point();
    Point(int, int);
    ~Point();

    int getX();
    int getY();
    void setX(int);
    void setY(int);
    void addX(int);
    void addY(int);

    bool operator == (Point);
    bool isPointInRect(Point p, int w, int h);
    bool checkRectCollide(Point, Point, Point);
};

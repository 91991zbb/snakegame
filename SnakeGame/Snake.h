#pragma once
#include "Common.h"
#include <deque>

class Snake {
private:
    deque<Point> body;
    Direction dir;
    bool growFlag;

public:
    Snake();
    void initSnake(int x, int y);
    void move();
    bool eatFood(Point food);
    bool checkCollision(int w, int h);
    void setDir(Direction d);
    const deque<Point>& getBody() const;
    Direction getDir() const;
    void setBody(const deque<Point>& newBody);
};
#ifndef SNAKE_H
#define SNAKE_H

#include "../common.h"
#include <vector>

struct Point { int x, y; };

class Snake {
public:
    void reset();
    void move(Direction d);
    void grow();
    bool wall() const;
    bool self() const;
    bool eat(const class Food& f) const;
    bool isAt(int x, int y) const;
    const std::vector<Point>& body() const { return b; }
    void setBody(const std::vector<Point>& body);
private:
    std::vector<Point> b;
};

#endif
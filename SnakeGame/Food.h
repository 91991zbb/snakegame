#pragma once
#include "Common.h"

class Food {
private:
    Point pos;
public:
    void spawn(int w, int h);
    Point getPos() const;
    void setPos(Point p);
};
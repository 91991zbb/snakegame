#include "Food.h"
#include <cstdlib>
#include <ctime>

void Food::spawn(int w, int h) {
    srand(time(0));
    pos.x = rand() % (w - 2) + 1;
    pos.y = rand() % (h - 2) + 1;
}

Point Food::getPos() const { return pos; }

void Food::setPos(Point p) { pos = p; }
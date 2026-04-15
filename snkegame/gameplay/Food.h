#ifndef FOOD_H
#define FOOD_H

class Food {
public:
    void spawn();
    int x() const { return px; }
    int y() const { return py; }
private:
    int px, py;
};

#endif
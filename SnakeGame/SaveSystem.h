#pragma once
#include "Snake.h"

struct SaveData {
    deque<Point> snake;
    Point food;
    int dir;
    int score;
};

class SaveSystem {
public:
    void save(SaveData data);
    bool load(SaveData& out);
};
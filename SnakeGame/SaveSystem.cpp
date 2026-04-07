#include "SaveSystem.h"
#include <fstream>

void SaveSystem::save(SaveData data) {
    ofstream f("save.txt");
    f << data.score << endl;
    f << data.dir << endl;
    f << data.food.x << " " << data.food.y << endl;
    for (auto& p : data.snake) f << p.x << " " << p.y << " ";
}

bool SaveSystem::load(SaveData& out) {
    ifstream f("save.txt");
    if (!f) return false;
    f >> out.score;
    f >> out.dir;
    f >> out.food.x >> out.food.y;
    int x, y;
    while (f >> x >> y) out.snake.push_back({x, y});
    return true;
}
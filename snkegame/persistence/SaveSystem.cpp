#include "SaveSystem.h"
#include <fstream>
#include <vector>

bool SaveSystem::save(const Snake& s, int score, SpeedLevel difficulty) {
    std::ofstream f("save.txt");
    if (!f) return false;
    f << score << "\n";
    f << static_cast<int>(difficulty) << "\n";
    auto& b = s.body();
    f << b.size() << "\n";
    for (auto& p : b) f << p.x << " " << p.y << "\n";
    return true;
}

bool SaveSystem::load(Snake& s, int& score, SpeedLevel& difficulty) {
    std::ifstream f("save.txt");
    if (!f) return false;

    int diffInt;
    int n;
    if (!(f >> score >> diffInt >> n)) return false;
    difficulty = static_cast<SpeedLevel>(diffInt);

    std::vector<Point> body;
    body.reserve(n);
    for (int i = 0; i < n; ++i) {
        Point p;
        if (!(f >> p.x >> p.y)) return false;
        body.push_back(p);
    }

    s.setBody(body);
    return true;
}
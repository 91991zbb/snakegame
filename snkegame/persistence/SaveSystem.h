#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "../gameplay/Snake.h"
#include "../common.h"

class SaveSystem {
public:
    bool save(const Snake& s, int score, SpeedLevel difficulty);
    bool load(Snake& s, int& score, SpeedLevel& difficulty);
};

#endif
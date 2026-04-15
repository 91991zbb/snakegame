#ifndef TIMESYSTEM_H
#define TIMESYSTEM_H

#include "../common.h"
#include <chrono>

class TimeSystem {
public:
    TimeSystem();
    void setSpeed(SpeedLevel l);
    bool needUpdate();
private:
    std::chrono::high_resolution_clock::time_point last;
    double interval = 0.5;
};

#endif
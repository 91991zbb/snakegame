#include "TimeSystem.h"

TimeSystem::TimeSystem() { last = std::chrono::high_resolution_clock::now(); }

void TimeSystem::setSpeed(SpeedLevel l) {
    if (l == LOW) interval = 0.5;
    else if (l == MEDIUM) interval = 0.25;
    else interval = 0.12;
}

bool TimeSystem::needUpdate() {
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> dt = now - last;
    if (dt.count() >= interval) {
        last = now;
        return true;
    }
    return false;
}
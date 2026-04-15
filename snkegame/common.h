#ifndef COMMON_H
#define COMMON_H

enum Direction {
    NONE, UP, DOWN, LEFT, RIGHT
};

enum GameState {
    MENU, RUNNING, PAUSED, GAME_OVER, EXIT
};

enum SpeedLevel {
    LOW = 0, MEDIUM, HIGH
};

#endif
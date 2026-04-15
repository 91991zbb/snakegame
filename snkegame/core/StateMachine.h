#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include "../common.h"

class StateMachine {
public:
    void setState(GameState s);
    GameState get() const;
private:
    GameState current = MENU;
};

#endif
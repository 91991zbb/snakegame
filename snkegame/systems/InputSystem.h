#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "../common.h"

class InputSystem {
public:
    char read() const;
    Direction parse(char k) const;
    bool opposite(Direction a, Direction b) const;
};

#endif
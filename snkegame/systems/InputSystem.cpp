#include "InputSystem.h"
#include <conio.h>

char InputSystem::read() const {
    if (_kbhit()) {
        char c = _getch();
        if (c == 0 || c == -32) { _getch(); return 0; }
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        return c;
    }
    return 0;
}

Direction InputSystem::parse(char k) const {
    if (k == 'w') return UP;
    if (k == 's') return DOWN;
    if (k == 'a') return LEFT;
    if (k == 'd') return RIGHT;
    return NONE;
}

bool InputSystem::opposite(Direction a, Direction b) const {
    return (a == UP && b == DOWN) || (a == DOWN && b == UP) ||
           (a == LEFT && b == RIGHT) || (a == RIGHT && b == LEFT);
}
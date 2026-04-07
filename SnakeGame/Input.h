#pragma once
#include "Snake.h"

class Game;

class Input {
public:
    void handleInput(Game& game, Snake& snake);
};
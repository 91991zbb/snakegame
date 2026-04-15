#ifndef GAMELOOP_H
#define GAMELOOP_H

#include "../common.h"
#include "StateMachine.h"
#include "../systems/InputSystem.h"
#include "../systems/TimeSystem.h"
#include "../systems/RenderSystem.h"
#include "../gameplay/Snake.h"
#include "../gameplay/Food.h"
#include "../persistence/SaveSystem.h"

class GameLoop {
public:
    GameLoop();
    void run();

private:
    void processInput();
    void update();
    void render();
    void resetGame();
    void checkCollisions();

    StateMachine m_state;
    InputSystem m_input;
    TimeSystem m_time;
    RenderSystem m_render;
    Snake m_snake;
    Food m_food;
    SaveSystem m_save;

    bool m_running;
    int m_score;
    SpeedLevel m_difficulty;
    Direction m_curDir, m_nextDir;
};

#endif
#pragma once
#include "Common.h"
#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "Input.h"
#include "SaveSystem.h"

class Game {
private:
    Snake snake;
    Food food;
    Renderer renderer;
    Input input;
    SaveSystem saveSystem;
    GameStatus status;
    int score;

public:
    Game();
    void run();
    void update();
    void reset();
    GameStatus getStatus() const { return status; }
    void pauseGame() { if (status == PLAYING) status = PAUSED; }
    void resumeGame() { if (status == PAUSED) status = PLAYING; }
    void startGame() { if (status == MENU) { reset(); status = PLAYING; } }
    void restartGame() { if (status == GAME_OVER) { reset(); status = PLAYING; } }
    void saveGame();
    void loadGame();
};
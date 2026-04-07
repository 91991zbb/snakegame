#include "Input.h"
#include "Game.h"
#include <cstdlib>

void Input::handleInput(Game& game, Snake& snake)
{
    if (!_kbhit()) return;
    char key = _getch();

    switch (key)
    {
        case 'w': case 'W': if (game.getStatus() == PLAYING) snake.setDir(UP); break;
        case 's': case 'S': 
            if (game.getStatus() == PLAYING) snake.setDir(DOWN); 
            else if (game.getStatus() == PAUSED || game.getStatus() == GAME_OVER) game.saveGame();
            break;
        case 'a': case 'A': if (game.getStatus() == PLAYING) snake.setDir(LEFT); break;
        case 'd': case 'D': if (game.getStatus() == PLAYING) snake.setDir(RIGHT); break;
        case 'p': case 'P': 
            if (game.getStatus() == PLAYING) game.pauseGame();
            else if (game.getStatus() == PAUSED) game.resumeGame();
            break;
        case 'l': case 'L': game.loadGame(); break;
        case 'r': case 'R': if (game.getStatus() == GAME_OVER) game.restartGame(); break;
        case 13: // Enter key
            if (game.getStatus() == MENU) game.startGame();
            break;
        case 'x': case 'X': exit(0); break;
    }
}
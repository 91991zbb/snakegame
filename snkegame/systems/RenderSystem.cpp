#include "RenderSystem.h"
#include <cstdlib>
#include <iostream>
#include <windows.h>

void RenderSystem::clear() { buffer = ""; }

void RenderSystem::menu() {
    buffer += "=== Snake Game ===\n";
    buffer += "1 Start Game\n";
    buffer += "l Load Save\n";
    buffer += "q Quit\n";
}

void RenderSystem::game(const Snake& s, const Food& f, int sc, SpeedLevel diff) {
    std::string diffStr;
    if (diff == LOW) diffStr = "Easy";
    else if (diff == MEDIUM) diffStr = "Medium";
    else diffStr = "Hard";
    buffer += "Score: " + std::to_string(sc) + "  Difficulty: " + diffStr + "  Press P to pause\n";
    buffer += "\033[33m######################\033[0m\n";  // Yellow border
    for (int y = 0; y < 20; y++) {
        buffer += "\033[33m#\033[0m";  // Yellow border
        for (int x = 0; x < 20; x++) {
            bool isBody = s.isAt(x, y);
            bool isFood = (f.x() == x && f.y() == y);
            if (isBody) buffer += "\033[32mO\033[0m";  // Green snake
            else if (isFood) buffer += "\033[31m*\033[0m";  // Red apple
            else buffer += " ";
        }
        buffer += "\033[33m#\033[0m\n";  // Yellow border
    }
    buffer += "\033[33m######################\033[0m\n";
    buffer += "Controls: W/A/S/D to move, P to pause\n";
}

void RenderSystem::pause() {
    buffer += "=== Paused ===\n";
    buffer += "R Resume  S Save  L Load  Q Quit\n";
}

void RenderSystem::over(int sc) {
    buffer += "=== Game Over ===\n";
    buffer += "Score: " + std::to_string(sc) + "\n";
    buffer += "M Menu  Q Quit\n";
}

void RenderSystem::flush() const {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = {0, 0};
    SetConsoleCursorPosition(hConsole, coord);
    std::cout << buffer;
}
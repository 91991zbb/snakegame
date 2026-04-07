#include "Renderer.h"
#include <iostream>
#include <windows.h>

Renderer::Renderer() {
    clearBuffer(frontBuffer);
    clearBuffer(backBuffer);
}

void Renderer::clearBuffer(char buffer[30][60]) {
    for (int y = 0; y < 30; y++)
        for (int x = 0; x < 60; x++)
            buffer[y][x] = ' ';
}

void Renderer::copyBuffer(char dest[30][60], char src[30][60]) {
    for (int y = 0; y < 30; y++)
        for (int x = 0; x < 60; x++)
            dest[y][x] = src[y][x];
}

void Renderer::render(const Snake& s, const Food& f, int score, GameStatus status) {
    // 在back buffer中构建画面
    clearBuffer(backBuffer);

    // 绘制边界
    for (int x = 0; x < 30; x++) {
        backBuffer[0][x] = '#';
        backBuffer[29][x] = '#';
    }
    for (int y = 0; y < 30; y++) {
        backBuffer[y][0] = '#';
        backBuffer[y][29] = '#';
    }

    // 绘制蛇身
    auto body = s.getBody();
    for (auto& p : body) {
        if (p.y >= 0 && p.y < 30 && p.x >= 0 && p.x < 30) {
            backBuffer[p.y][p.x] = 'O';
        }
    }

    // 绘制食物
    Point food = f.getPos();
    if (food.y >= 0 && food.y < 30 && food.x >= 0 && food.x < 30) {
        backBuffer[food.y][food.x] = '*';
    }

    // Swap buffers: 将back buffer复制到front buffer
    copyBuffer(frontBuffer, backBuffer);

    // 一次性输出front buffer到屏幕，避免闪烁
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CHAR_INFO buffer[30][30];
    COORD size = {30, 30};
    COORD coord = {0, 0};
    SMALL_RECT rect = {0, 0, 29, 29};

    for (int y = 0; y < 30; y++) {
        for (int x = 0; x < 30; x++) {
            char ch = frontBuffer[y][x];
            WORD attr;
            if (ch == '#') {
                attr = 14; // 黄色边界
            } else if (ch == '*') {
                attr = 12; // 红色苹果
            } else {
                attr = 7; // 默认颜色
            }
            buffer[y][x].Char.AsciiChar = ch;
            buffer[y][x].Attributes = attr;
        }
    }

    WriteConsoleOutput(hConsole, (CHAR_INFO*)buffer, size, coord, &rect);

    // 显示状态信息
    COORD statusCoord = {0, 30};
    SetConsoleCursorPosition(hConsole, statusCoord);
    cout << "Score: " << score;
    switch (status) {
        case PLAYING: cout << "  [Playing] W/A/S/D: Move, P: Pause, S: Save, L: Load, X: Exit"; break;
        case PAUSED: cout << "  [Paused] P: Resume, S: Save, L: Load, X: Exit"; break;
        case GAME_OVER: cout << "  [Game Over] R: Restart, L: Load, X: Exit"; break;
        case MENU: cout << "  [Menu] Enter: Start, L: Load, X: Exit"; break;
    }
    cout << endl;
}
#pragma once

#include <iostream>
#include <deque>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>

using namespace std;

// 统一结构体名：Point（P大写，oint小写）
struct Point
{
    int x;
    int y;

    bool operator==(const Point& other) const
    {
        return x == other.x && y == other.y;
    }
};

enum Direction
{
    UP, DOWN, LEFT, RIGHT
};

enum GameStatus
{
    PLAYING, PAUSED, GAME_OVER, MENU
};
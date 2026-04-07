#pragma once
#include "Snake.h"
#include "Food.h"
#include "Common.h"

class Renderer {
private:
    char frontBuffer[30][60];
    char backBuffer[30][60];
    void clearBuffer(char buffer[30][60]);
    void copyBuffer(char dest[30][60], char src[30][60]);
public:
    Renderer();
    void render(const Snake& s, const Food& f, int score, GameStatus status);
};
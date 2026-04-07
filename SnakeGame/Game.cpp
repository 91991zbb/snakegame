#include "Game.h"
#include <windows.h>

Game::Game() {
    reset();
    status = MENU;
}

void Game::reset() {
    snake.initSnake(10, 10);
    food.spawn(29, 29);
    score = 0;
}

void Game::update() {
    if (status != PLAYING) return;
    snake.move();

    if (snake.eatFood(food.getPos())) {
        score += 10;
        food.spawn(29, 29);
    }

    if (snake.checkCollision(30, 30)) {
        status = GAME_OVER;
    }
}

void Game::run() {
    while (true) {
        input.handleInput(*this, snake);
        update();
        renderer.render(snake, food, score, status);
        Sleep(120);
    }
}

void Game::saveGame() {
    SaveData data;
    data.snake = snake.getBody();
    data.food = food.getPos();
    data.dir = static_cast<int>(snake.getDir());
    data.score = score;
    saveSystem.save(data);
}

void Game::loadGame() {
    SaveData data;
    if (saveSystem.load(data)) {
        snake.setBody(data.snake);
        snake.setDir(static_cast<Direction>(data.dir));
        food.setPos(data.food);
        score = data.score;
        status = PLAYING;
    }
}
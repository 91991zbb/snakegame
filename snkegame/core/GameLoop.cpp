#include "GameLoop.h"
#include <chrono>
#include <thread>

GameLoop::GameLoop()
    : m_running(true), m_score(0), m_difficulty(LOW), m_curDir(NONE), m_nextDir(NONE) {
    m_state.setState(MENU);
    m_time.setSpeed(LOW);
}

void GameLoop::run() {
    while (m_running) {
        processInput();
        if (m_time.needUpdate() && m_state.get() == RUNNING)
            update();
        render();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void GameLoop::processInput() {
    char key = m_input.read();
    GameState s = m_state.get();

    if (s == MENU) {
        if (key == '1') { resetGame(); m_state.setState(RUNNING); }
        if (key == 'l') {
            if (m_save.load(m_snake, m_score, m_difficulty)) {
                m_curDir = RIGHT;
                m_nextDir = RIGHT;
                m_time.setSpeed(m_difficulty);
                m_state.setState(RUNNING);
            }
        }
        if (key == 'q') m_state.setState(EXIT);
    }
    else if (s == RUNNING) {
        if (key == 'p') { m_state.setState(PAUSED); return; }
        Direction d = m_input.parse(key);
        if (d != NONE && !m_input.opposite(d, m_curDir))
            m_nextDir = d;
    }
    else if (s == PAUSED) {
        if (key == 'r') m_state.setState(RUNNING);
        if (key == 's') { m_save.save(m_snake, m_score, m_difficulty); return; }
        if (key == 'l') {
            if (m_save.load(m_snake, m_score, m_difficulty)) {
                m_curDir = RIGHT;
                m_nextDir = RIGHT;
                m_time.setSpeed(m_difficulty);
                m_state.setState(RUNNING);
            }
            return;
        }
        if (key == 'q') m_state.setState(EXIT);
    }
    else if (s == GAME_OVER) {
        if (key == 'm') m_state.setState(MENU);
        if (key == 'q') m_state.setState(EXIT);
    }
    else if (s == EXIT) m_running = false;
}

void GameLoop::update() {
    if (m_nextDir != NONE) m_curDir = m_nextDir;
    m_snake.move(m_curDir);
    checkCollisions();
}

void GameLoop::render() {
    m_render.clear();
    switch (m_state.get()) {
        case MENU: m_render.menu(); break;
        case RUNNING: m_render.game(m_snake, m_food, m_score, m_difficulty); break;
        case PAUSED: m_render.pause(); break;
        case GAME_OVER: m_render.over(m_score); break;
        case EXIT: break;
    }
    m_render.flush();
}

void GameLoop::resetGame() {
    m_score = 0;
    m_difficulty = LOW;
    m_curDir = RIGHT;
    m_nextDir = RIGHT;
    m_snake.reset();
    m_food.spawn();
    m_time.setSpeed(LOW);
}

void GameLoop::checkCollisions() {
    if (m_snake.self()) {
        m_state.setState(GAME_OVER);
        return;
    }
    if (m_snake.eat(m_food)) {
        m_food.spawn();
        m_score++;
        m_snake.grow();
        // Increase speed based on score
        if (m_score >= 10) {
            m_difficulty = HIGH;
            m_time.setSpeed(HIGH);
        }
        else if (m_score >= 5) {
            m_difficulty = MEDIUM;
            m_time.setSpeed(MEDIUM);
        }
        else {
            m_difficulty = LOW;
            m_time.setSpeed(LOW);
        }
    }
}
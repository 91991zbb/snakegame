#include "Snake.h"

Snake::Snake() {
    dir = RIGHT;
    growFlag = false;
}

void Snake::initSnake(int x, int y) {
    body.clear();
    body.push_back({x, y});
    body.push_back({x-1, y});
    body.push_back({x-2, y});
    dir = RIGHT;
}

void Snake::move() {
    Point head = body.front();
    Point newHead = head;

    switch (dir) {
        case UP: newHead.y--; break;
        case DOWN: newHead.y++; break;
        case LEFT: newHead.x--; break;
        case RIGHT: newHead.x++; break;
    }

    body.push_front(newHead);
    if (!growFlag) body.pop_back();
    else growFlag = false;
}

bool Snake::eatFood(Point f) {
    if (body.front() == f) {
        growFlag = true;
        return true;
    }
    return false;
}

bool Snake::checkCollision(int w, int h) {
    Point head = body.front();
    if (head.x <= 0 || head.x >= w || head.y <= 0 || head.y >= h)
        return true;
    for (size_t i = 1; i < body.size(); i++)
        if (body[i] == head) return true;
    return false;
}

void Snake::setDir(Direction d) {
    if ((dir == UP && d == DOWN) || (dir == DOWN && d == UP) ||
        (dir == LEFT && d == RIGHT) || (dir == RIGHT && d == LEFT)) return;
    dir = d;
}

const deque<Point>& Snake::getBody() const {
    return body;
}

Direction Snake::getDir() const {
    return dir;
}

void Snake::setBody(const deque<Point>& newBody) {
    body = newBody;
}
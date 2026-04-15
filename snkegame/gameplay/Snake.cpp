#include "Snake.h"
#include "Food.h"

void Snake::reset() {
    b.clear();
    b.push_back({10,10});
    b.push_back({9,10});
    b.push_back({8,10});
}

void Snake::move(Direction d) {
    Point head = b[0];
    if (d == UP) head.y--;
    if (d == DOWN) head.y++;
    if (d == LEFT) head.x--;
    if (d == RIGHT) head.x++;
    // Wrap around the edges
    head.x = (head.x + 20) % 20;
    head.y = (head.y + 20) % 20;
    b.insert(b.begin(), head);
    b.pop_back();
}

void Snake::grow() { b.push_back(b.back()); }

void Snake::setBody(const std::vector<Point>& body) { b = body; }

bool Snake::wall() const {
    Point h = b[0];
    return h.x<0||h.x>=20||h.y<0||h.y>=20;
}

bool Snake::self() const {
    if (b.empty()) return false;
    Point h = b[0];
    for (size_t i = 1; i < b.size(); ++i)
        if (b[i].x == h.x && b[i].y == h.y) return true;
    return false;
}

bool Snake::eat(const Food& f) const {
    return b[0].x==f.x() && b[0].y==f.y();
}

bool Snake::isAt(int x, int y) const {
    for (auto& p : b) if (p.x==x&&p.y==y) return true;
    return false;
}
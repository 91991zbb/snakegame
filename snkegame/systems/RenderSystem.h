#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include "../gameplay/Snake.h"
#include "../gameplay/Food.h"
#include <string>

class RenderSystem {
public:
    void clear();
    void menu();
    void game(const Snake& s, const Food& f, int sc, SpeedLevel diff);
    void pause();
    void over(int sc);
    void flush() const;
private:
    std::string buffer;
};

#endif
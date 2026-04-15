#include "Food.h"
#include <cstdlib>
#include <ctime>

void Food::spawn() {
    static bool first = true;
    if (first) { srand(time(0)); first = false; }
    px = rand()%20;
    py = rand()%20;
}
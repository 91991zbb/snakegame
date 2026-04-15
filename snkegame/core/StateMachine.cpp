#include "StateMachine.h"

void StateMachine::setState(GameState s) { current = s; }
GameState StateMachine::get() const { return current; }
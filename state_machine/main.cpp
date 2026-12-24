#include <iostream>
#include "state_machine.h"

int main() {
    FSM new_fsm;
    StateA state_a;

    new_fsm.push(&state_a);
    new_fsm.update();
    new_fsm.pop();

}
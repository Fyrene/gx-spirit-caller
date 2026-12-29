#include "password/game/ov009_core.h"
#include <stdio.h>

void trace_password(int tick) {
    const Keypad *k = &gOv009_Keypad;
    fprintf(stderr, "password %d %d %u %d %u %d %d %d %d %d %d %d %u %u %u\n",
        tick, gOv009_Password.step, k->digits, k->position, (unsigned)k->card, k->price,
        k->state, k->step, k->column, k->row, gOv009_Display.state, gOv009_Display.timer,
        gSave.points, gSave.passwordPointsSpent, (u16)gSave.passwordCardsBought);
}

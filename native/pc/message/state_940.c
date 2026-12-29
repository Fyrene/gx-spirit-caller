#include "states.h"
int Ov002_UpdateDuelStartDelay(BoardMessage *self) {
    int state = self->step;
    switch (state) {
    case 0:
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 0x96) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    case 2:
        self->cooldown = 0xc;
        self->mode = 0;
        return 0;
    default:
        break;
    }
    self->timer = self->timer + 1;
    return 1;
}

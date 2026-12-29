#include "states.h"
int Ov002_UpdateHandShuffleEffect(BoardMessage *self) {
    int state = self->step;
    switch (state) {
    case 0:
        Sound_PlayEffect(0x33, -1, 0, 1);
        self->pulseTarget = self->value;
        self->pulse = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        int v = self->timer;
        if (v > 8) {
            v = 0x10 - v;
        }
        self->pulse = (v << 8) / 8;
        if (self->timer >= 0x10) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        self->pulse = 0;
        self->cooldown = 0xc;
        self->mode = 0;
        return 0;
    default:
        break;
    }
    self->timer = self->timer + 1;
    return 1;
}

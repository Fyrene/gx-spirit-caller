#include "states.h"
int func_ov002_022bd428(BoardMessage *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1af8.visible = 0;
        self->enabled = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15)
            break;
        func_ov002_022bdb88(data_ov002_022d28fc.slots, 7, self->value, 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        int t = self->timer;
        if (t == 75 || t == 90) {
            Sound_PlayEffect(0x3b, -1, 0, 1);
        } else if (t == 155) {
            Sound_PlayEffect(0x4a, -1, 0, 1);
        }
        if (pc_effect_active(7))
            break;
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3:
        if (self->timer < 15)
            break;
        self->step = 4;
        self->timer = 0;
        break;
    case 4:
        data_ov002_022d1af8.visible = 1;
        self->enabled = 1;
        self->cooldown = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}

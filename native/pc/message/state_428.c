#include "states.h"
int Ov002_UpdateDieRollEffect(BoardMessage *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->enabled = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15)
            break;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 7, self->value, 0, 0);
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
        gOv002_DuelStatus.visible = 1;
        self->enabled = 1;
        self->cooldown = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}

#include "states.h"
static inline int high(unsigned v) { return v >> 16; }
int Ov002_UpdateCoinTossEffect(BoardMessage *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->enabled = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        unsigned int v;
        int n, a, b;
        if (self->timer < 15)
            break;
        v = (unsigned)self->value;
        n = (unsigned short)v;
        a = (unsigned char)(unsigned short)high(v);
        b = (unsigned char)((unsigned short)high(v) >> 8);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 8,
                            (unsigned char)n | ((a & 15) << 8) | ((b & 15) << 12), 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        unsigned int v = (unsigned)self->value;
        int n = (unsigned short)v;
        int a = (unsigned char)(unsigned short)high(v);
        int b = (unsigned char)((unsigned short)high(v) >> 8);
        int t = self->timer;
        if (t == 45 || t == 99)
            Sound_PlayEffect(0x37, -1, 0, 1);
        if (n != 1) {
            t = self->timer;
            if (t == 35 || t == 55 || t == 89 || t == 109)
                Sound_PlayEffect(0x37, -1, 0, 1);
        }
        if (self->timer == 165) {
            int found = 0;
            int i;
            for (i = 0; i < n; i++) {
                if ((a & 1) == ((b >> i) & 1)) {
                    found = 1;
                    break;
                }
            }
            if (found)
                Sound_PlayEffect(0x4a, -1, 0, 1);
        }
        if (pc_effect_active(8))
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

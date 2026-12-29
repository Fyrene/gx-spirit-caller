typedef unsigned short u16;

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int gOv002_Chain[];
extern char gOv002_Duel[];
extern int Ov002_GetTargetCopy(struct S *self, int a);
extern int Ov002_FindInGrave(unsigned int bit, int b);
extern int Ov002_ReturnGraveCardToHandOrExtra(struct S *self, int a, void *p);
extern void Ov002_AddPlayerEffect(int bit, int f0, int k, int v);

int Ov002_ResolveFairyOfTheSpring(struct S *self) {
    switch (gOv002_Chain[0x5a8 / 4]) {
    case 0x80: {
        int idx = Ov002_FindInGrave(self->bit0, Ov002_GetTargetCopy(self, 0));
        unsigned int b;
        if (idx < 0) {
            return 0;
        }
        b = self->bit0;
        Ov002_ReturnGraveCardToHandOrExtra(self, self->bit0, gOv002_Duel + (b & 1) * 0x868 + 0x418 + idx * 4);
        return 0x7f;
    }
    case 0x7f: {
        unsigned int v = Ov002_GetTargetCopy(self, 0);
        Ov002_AddPlayerEffect(self->bit0, self->f0, 1, (u16)v);
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveFairyOfTheSpring)

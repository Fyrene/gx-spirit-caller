typedef unsigned short u16;

struct S {
    u16 id;
    u16 side : 1;
    u16 _p2a : 5;
    u16 type : 6;
    u16 _p2b : 4;
    u16 _p4a : 2;
    u16 skip : 1;
    u16 _p4b : 13;
};

extern int Ov002_GetSlotCardId(int a, int b);
extern int Card_HasSameName(int a, int b);
extern int Ov002_IsSlotUnaffectedByEffect(void *self, int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_AddPlayerEffect(int a, int b, int c, int d);
extern int Ov002_ResolveDestroyFittingSlots(void *self);

int Ov002_ResolveBurstStreamOfDestruction(struct S *self) {
    int i;

    if (self->skip) {
        return 0;
    }
    if (self->type != 0x23) {
        for (i = 0; i <= 4; i++) {
            if (Card_HasSameName(Ov002_GetSlotCardId(self->side, i), 0xfa7) != 0
                && Ov002_IsSlotUnaffectedByEffect(self, self->side, i) != 0) {
                Ov002_QueueAddSlotEffect(self->side, i, self->id, 1, 0);
            }
        }
        Ov002_AddPlayerEffect(self->side, self->id, 1, 0);
    }
    return Ov002_ResolveDestroyFittingSlots(self);
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveBurstStreamOfDestruction)

typedef unsigned short u16;

struct Self {
    u16 f0;
    u16 side:1;
    u16 slot:5;
    u16 pad:6;
    u16 mode:2;
    u16 rest:2;
    u16 pad4:6;
    u16 key:9;
    u16 rest4:1;
};

struct Row {
    unsigned id:13;
    unsigned bit13:1;
    unsigned pad:8;
    unsigned fieldA:8;
    unsigned rest:2;
};

struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];

/* Like Ov002_ResolveSendSelfToGraveOrDraw, this caller forwards r1. The callee ignores it. */
extern int Ov002_ResolveSendActiveSelfToGrave(struct Self *self);
extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_RemoveSlotsFromPlay(void *a, int b, int c);
extern unsigned int Ov002_CountSetBits(unsigned int x);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

int Ov002_ResolveRemoveFittingSlotsOrBurySelf(struct Self *self) {
    if (self->mode == 1)
        return Ov002_ResolveSendActiveSelfToGrave(self);

    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.count = Ov002_CountSetBits(
            Ov002_RemoveSlotsFromPlay(self, Ov002_GetFittingSlots(self), 2));
        return 0x7f;
    case 0x7f: {
        char *base = gOv002_Duel + (self->side & 1) * 0x868 + 0x30;
        struct Row *row = (struct Row *)(base + self->slot * 20);

        if (self->key != row->fieldA * 2 + row->bit13)
            return 0;
        if (*(u16 *)(gOv002_Duel_SlotActive + (self->side & 1) * 0x868 + self->slot * 20) == 0)
            return 0;
        Ov002_QueueAddSlotEffect(self->side, self->slot, self->f0, 3,
                            (u16)(gOv002_Chain.count * 300));
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRemoveFittingSlotsOrBurySelf)

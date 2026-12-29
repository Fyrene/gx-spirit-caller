#include "game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; u16 pad:6; u16 value:9; u16 end:1; } Card021c1e44;
typedef struct { char pad[0x5a8]; int state; int counter; } State;
extern State gOv002_Chain;

extern char gOv002_Duel_SlotActive[];

extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int a, int b, int c);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueSwapSlots(int player, unsigned short a, unsigned short b);
extern int Ov002_CountFittingSlotsOf(void *a, int b);
extern void Ov002_RequestChooseEffectTarget(int arg0, int arg1, int arg2);
int Ov002_ResolveSwapSelectedControl(Card021c1e44 *self) {
    int side, off, row;
    Ov002Slot *slot;
    switch (gOv002_Chain.state) {
    case 0x80: {
        row = self->field * 20;
        side = self->flag0;
        off = (side & 1) * 0x868;
        slot = &gOv002_Duel.players[side & 1].slots[self->field];
        if (self->value != slot->card.index * 2 + slot->card.player) return 0;
        if (*(u16 *)(gOv002_Duel_SlotActive + off + row) == 0) return 0;
        if (Ov002_CountFittingSlotsOf(self, 1-side) == 0) return 0;
        Ov002_RequestChooseEffectTarget(1-self->flag0, self->f0, self->flag0);
        return 0x7d;
    }
    case 0x7d:
        gOv002_Chain.counter = (gOv002_Duel.replyValues[0] >> 8) & 0xff;
        return 0x7c;
    case 0x7c:
        if (Ov002_IsSlotUnaffectedByEffect(self, self->flag0, self->field) != 0) return 0;
        if (Ov002_CanChangeControl(self->flag0, self->field, self->f0) == 0) return 0;
        if (Ov002_IsSlotUnaffectedByEffect(self, 1-self->flag0, gOv002_Chain.counter) != 0) return 0;
        if (Ov002_CanChangeControl(1-self->flag0, gOv002_Chain.counter, self->f0) == 0) return 0;
        Ov002_QueueAddSlotEffect(self->flag0, self->field, self->f0, 5, (u16)(1-self->flag0));
        Ov002_QueueAddSlotEffect(1-self->flag0, gOv002_Chain.counter, self->f0, 5, self->flag0);
        Ov002_QueueSwapSlots(self->flag0,
            (u16)((unsigned char)self->flag0 | ((unsigned char)self->field << 8)),
            (u16)((unsigned char)(1-self->flag0) | ((unsigned char)gOv002_Chain.counter << 8)));
        return 0;
    default: return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSwapSelectedControl)

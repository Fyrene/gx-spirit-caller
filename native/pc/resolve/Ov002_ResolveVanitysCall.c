#include "game/ov002_chain_state.h"
#include "../../../src/overlay002/ov002_core.h"

struct Slot0223aa68 {
    u16 id;
    u16 b0 : 1;
    u16 idx5 : 5;
    u16 _rest2 : 10;
    u16 _fbit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 _pad45 : 2;
    u16 val9 : 9;
    u16 _pad15 : 1;
    char _pad[0x12];
};

struct Self0223aa68 {
    char _pad[2];
    u16 b0 : 1;
};

extern struct Slot0223aa68 gOv002_ChainLinks[];
extern int IsValue12D3Or147E(int a0);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int idx, int value);
extern int Ov002_DestroyNegatedSlot(void *arg0, int arg1, int arg2);
extern void Ov002_RequestVanitysCallNegation(int arg0, int arg1);

int Ov002_ResolveVanitysCall(struct Self0223aa68 *self) {
    int i = gOv002_Chain.current - 1;
    struct Slot0223aa68 *s;
    if (i >= 0) {
        s = &gOv002_ChainLinks[i];
        do {
            if (IsValue12D3Or147E(s->id) == 0) {
                s->bit1 = 1;
                s->bit2 = s->bit1;
                s->bit3 = s->bit2;
                Ov002_DisableSlotCopyAndShowNegation(s->b0, s->idx5, s->val9);
                if (s->idx5 <= 0xa) {
                    Ov002_DestroyNegatedSlot(self, s->b0, s->idx5);
                }
            }
            if (i > 0) s--;
        } while (--i >= 0);
    }
    Ov002_RequestVanitysCallNegation(1 - self->b0, gOv002_Chain.current);
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveVanitysCall)

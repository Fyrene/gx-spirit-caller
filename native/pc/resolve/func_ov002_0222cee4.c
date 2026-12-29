struct Ov002W2 {
    unsigned short a : 1;
    unsigned short idx : 5;
    unsigned short rest : 10;
};

struct Ov002W4 {
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short mid : 2;
    unsigned short val : 9;
    unsigned short top : 1;
};

struct Ov002Ent {
    unsigned short w0;
    struct Ov002W2 w2;
    struct Ov002W4 w4;
};

struct Ov002Ce288 {
    char pad[0x5a8];
    int mode;
};

extern struct Ov002Ce288 gOv002_Chain;
extern void Ov002_DisableSlotCopyAndShowNegation(int a, int b, int c);
extern int Ov002_DestroyNegatedSlot(void *a, int b, int c);
extern int Ov002_DrawCards(int a, int b);

int Ov002_ResolveNegateDestroyAndDraw(struct Ov002Ent *self, struct Ov002Ent *ent) {
    int mode = gOv002_Chain.mode;
    if (mode != 0x7f) {
        if (mode == 0x80) {
            ent->w4.b1 = 1;
            ent->w4.b2 = ent->w4.b1;
            ent->w4.b3 = ent->w4.b2;
            Ov002_DisableSlotCopyAndShowNegation(ent->w2.a, ent->w2.idx, ent->w4.val);
            if (ent->w2.idx <= 10) {
                if (Ov002_DestroyNegatedSlot(self, ent->w2.a, ent->w2.idx) != 0) {
                    return 0x7f;
                }
            }
        }
    } else {
        Ov002_DrawCards(self->w2.a, 1);
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveNegateDestroyAndDraw, 1)

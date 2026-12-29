typedef unsigned int u32;
extern char gOv002_Duel[];

struct Ov002287Self {
    unsigned short f_0;
    unsigned short f2_b0 : 1;
    unsigned short : 15;
    unsigned short f_4;
};

extern int Ov002_CountFreeMonsterZones(unsigned bit);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_FindInGrave(unsigned bit, unsigned field9);
extern int Ov002_CanSpecialSummonFromGrave(int bit, int bit2, int idx);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);

int Ov002_ResolveReviveSelf(struct Ov002287Self *self) {
    int idx;
    char *ptr;

    if (!Ov002_CountFreeMonsterZones(self->f2_b0)) {
        return 0;
    }
    if (!Ov002_CanSpecialSummon(self->f2_b0)) {
        return 0;
    }
    idx = Ov002_FindInGrave(self->f2_b0, ((unsigned)(self->f_4 << 17)) >> 23);
    if (idx >= 0) {
        if (Ov002_CanSpecialSummonFromGrave(self->f2_b0, self->f2_b0, idx)) {
            ptr = gOv002_Duel + (self->f2_b0 & 1) * 0x868 + 0x418 + idx * 4;
            Ov002_StartSpecialSummonAskPosition(self->f2_b0, ptr, 1, self->f_0 << 16);
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReviveSelf)

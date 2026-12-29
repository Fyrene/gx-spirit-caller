#include "game/ov002_duel_bytes.h"
#include "../../../src/overlay002/ov002_core.h"

struct Ov002A9cSelf {
    char _pad0[2];
    unsigned short f2_b0 : 1;
    unsigned short : 15;
    unsigned short f_4;
};

extern int Ov002_FindInGrave(unsigned bit, unsigned field9);
extern int Ov002_ReturnGraveCardToHandOrExtra(void *self, int bit, void *ptr);

int Ov002_ResolveRecoverSelfFromGrave(struct Ov002A9cSelf *self, int unused1) {
    (void)unused1;
    int idx;
    char *ptr;

    idx = Ov002_FindInGrave(self->f2_b0, ((unsigned)(self->f_4 << 17)) >> 23);
    if (idx >= 0) {
        ptr = gOv002_Duel + (self->f2_b0 & 1) * 0x868 + 0x418 + idx * 4;
        Ov002_ReturnGraveCardToHandOrExtra(self, self->f2_b0, ptr);
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveRecoverSelfFromGrave)

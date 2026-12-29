#include "game/ov002_duel.h"

extern int Ov002_ResolveNegateAndDestroyEffect(void *self, void *a1);

struct S {
    unsigned short a;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short pad : 10;
    unsigned short pad2 : 6;
    unsigned short key : 9;
    unsigned short pad3 : 1;
};

int Ov002_ResolveNegateAndDestroyIfActive(struct S *self, void *a1) {
    Ov002CardWord *w = &gOv002_Duel.players[self->side & 1].slots[self->idx].card;

    if (self->key != w->index * 2 + w->player) {
        return 0;
    }
    if (gOv002_Duel.players[self->side & 1].slots[self->idx].active == 0) {
        return 0;
    }
    return Ov002_ResolveNegateAndDestroyEffect(self, a1);
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveNegateAndDestroyIfActive, 0)

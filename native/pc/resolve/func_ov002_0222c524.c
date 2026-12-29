#include "game/ov002_duel.h"

struct hdr { unsigned short pad; unsigned short side : 1; };

extern int Ov002_ResolveDestroyFittingSlots(void *a);

int Ov002_ResolveDestroyWithSanctuary(struct hdr *p) {
    if (gOv002_Duel.players[p->side & 1].slots[10].active == 0) {
        return 0;
    }
    if (gOv002_Duel.players[p->side & 1].slots[10].card.id != 0x175e) {
        return 0;
    }
    return Ov002_ResolveDestroyFittingSlots(p);
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyWithSanctuary)

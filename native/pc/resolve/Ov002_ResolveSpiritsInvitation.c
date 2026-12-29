#include "game/ov002_duel.h"

struct F_bits {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F_Self {
    unsigned short f0;
    struct F_bits f2;
};
struct ce288 {
    char pad[0x5a8];
    int state;
};

extern struct ce288 gOv002_Chain;

extern int Ov002_CanActivateEffect(struct F_Self *self, void *a);
extern void Ov002_RequestChooseEffectTarget(int a, int b, int c);
extern int Ov002_ReturnSlotToHand(struct F_Self *self, int a, int b);

int Ov002_ResolveSpiritsInvitation(struct F_Self *self, void *unused) {
    unsigned short v;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, unused) != 0)
            return 0x7f;
        return 0;
    case 0x7f:
        Ov002_RequestChooseEffectTarget(1 - self->f2.bit0, self->f0, 0);
        return 0x7e;
    case 0x7e: {
        v = gOv002_Duel.replyValues[0];
        Ov002_ReturnSlotToHand(self, v & 0xff, (v >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveSpiritsInvitation, 0)

#include "game/ov002_duel.h"

struct Self {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short type : 6;
    unsigned short rest : 4;
};
struct State { char pad[0x5b4]; int state; };
extern struct State gOv002_Chain;

extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern void Ov002_SendHandCardAsCost(int arg0, int arg1);
int Ov002_StartReversalQuiz(struct Self *self) {
    if (self->type != 0x23) {
    switch (gOv002_Chain.state) {
    case 0: {
        int sh = self->side << 4;
        Ov002_SendSlotsWithoutSourceId(&self->f0, (1 << (sh + self->idx)) ^ (0xffff << sh));
        gOv002_Chain.state++;
        return 0;
    }
    case 1:
        if (gOv002_Duel.players[self->side & 1].handCount != 0) {
            Ov002_SendHandCardAsCost(self->side, 0);
            return 0;
        }
        gOv002_Chain.state++;
        return 0;
    }
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartReversalQuiz)

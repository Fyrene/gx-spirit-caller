#include "game/ov002_duel.h"

struct S7f08 {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short type : 6;
    unsigned short rest : 4;
};

struct G288 {
    char pad[0x5b4];
    int state;
};

extern struct G288 gOv002_Chain;

extern int Ov002_RemoveSlotsFromPlay(struct S7f08 *self, unsigned int mask, int c);
extern void Ov002_QueueRemoveHandCardAndCheckPenalty(int side, int b);

int Ov002_StartCardOfSanctity(struct S7f08 *self) {
    if (self->type == 0x23) return 1;
    switch (gOv002_Chain.state) {
    case 0: {
        int sh = self->side << 4;
        Ov002_RemoveSlotsFromPlay(self, ~(1u << (sh + self->idx)) & (0xffffu << sh), 0);
        gOv002_Chain.state++;
        return 0;
    }
    case 1:
        if (gOv002_Duel.players[self->side & 1].handCount != 0) {
            Ov002_QueueRemoveHandCardAndCheckPenalty(self->side, 0);
            return 0;
        }
        gOv002_Chain.state++;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartCardOfSanctity)

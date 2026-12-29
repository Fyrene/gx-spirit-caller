#include "game/ov002_duel.h"

struct Flags { unsigned short bit0:1; unsigned short rest:15; };
struct Self { unsigned short pad; struct Flags f2; };

extern int Ov002_AiShouldKeepCard(unsigned int side, int mode, int id);
extern int Ov002_AiIsPriorityCard(unsigned int id, int mode);
int Ov002_AiShouldRecoverPriorityCard(struct Self *self) {
    int i;
    unsigned int id;
    i=0;
    if ((unsigned)i < gOv002_Duel.players[self->f2.bit0 & 1].handCount) {
        do {
            id = gOv002_Duel.players[self->f2.bit0 & 1].hand[i].id;
            if (Ov002_AiShouldKeepCard(self->f2.bit0, 1, (unsigned short)id)) return 0;
            if (Ov002_AiIsPriorityCard(id, 0)) return 0;
            i++;
        } while ((unsigned)i < gOv002_Duel.players[self->f2.bit0 & 1].handCount);
    }
    i=0;
    if ((unsigned)i < gOv002_Duel.players[self->f2.bit0 & 1].graveCount) {
        do {
            id = gOv002_Duel.players[self->f2.bit0 & 1].grave[i].id;
            if (Ov002_AiIsPriorityCard(id, 0)) return 1;
            i++;
        } while ((unsigned)i < gOv002_Duel.players[self->f2.bit0 & 1].graveCount);
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiShouldRecoverPriorityCard(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldRecoverPriorityCard((void *)card);
}

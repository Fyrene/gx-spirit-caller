typedef struct Entity {
    unsigned short id;
    unsigned short turn : 1;
} Entity;

extern int Ov002_CountInHand(int player, int code);
extern int Ov002_AiCountPriorityMonsterTargets(void *e, int side, int one);
extern int Ov002_CountFittingSlotsOf(void *a, int b);

int Ov002_AiUsesArmedDragonLV7(Entity *e) {
    if (Ov002_CountInHand(e->turn, 0x198c) != 0)
        return 0;
    if (Ov002_AiCountPriorityMonsterTargets(e, 1 - e->turn, 1) != 0)
        return 1;
    return Ov002_CountFittingSlotsOf(e, 1 - e->turn) > 1;
}

#include "tests.h"

int test_Ov002_AiUsesArmedDragonLV7(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesArmedDragonLV7((void *)card);
}

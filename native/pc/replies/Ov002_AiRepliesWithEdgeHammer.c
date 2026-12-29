#include "game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short b0 : 1; unsigned short mid : 14; unsigned short b15 : 1; };

extern int Ov002_GetFittingSlotsInCurrentMode(void *arg0);
extern int Ov002_AiPickSlotByScore(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_AiScoreByBaseAttack(int player, int idx);

int Ov002_AiRepliesWithEdgeHammer(struct Self *self) {
    int mask;
    int result;
    self->b15 = 1;
    mask = Ov002_GetFittingSlotsInCurrentMode(self);
    result = Ov002_AiPickSlotByScore(1 - self->b0, mask, Ov002_AiScoreByBaseAttack);
    self->b15 = 0;
    if (result >= 0) {
        int value = Ov002_GetSlotBaseAttack(1 - self->b0, result);
        if (gOv002_Duel.players[(1 - self->b0) & 1].lifePoints <= value)
            return 1;
    }
    return 0;
}


#include "tests.h"

int test_Ov002_AiRepliesWithEdgeHammer(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithEdgeHammer((void *)card);
}

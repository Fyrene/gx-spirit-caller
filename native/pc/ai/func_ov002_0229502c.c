#include "game/ov002_duel.h"

struct Self { u16 f0; u16 bit0 : 1; u16 rest : 15; };

extern int Ov002_GetFittingSlotsInCurrentMode(void *arg0);
extern int Ov002_AiPickSlotByScore(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_AiScoreByBaseAttack(int player, int idx);
int Ov002_AiCanWinWithHalfBaseAttack(struct Self *self) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(self);
    int index = Ov002_AiPickSlotByScore(self->bit0, mask, Ov002_AiScoreByBaseAttack);
    if (index >= 0) {
        int value = Ov002_GetSlotBaseAttack(self->bit0, index);
        if (gOv002_Duel.players[(1 - self->bit0) & 1].lifePoints <= value / 2) return 1;
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiCanWinWithHalfBaseAttack(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiCanWinWithHalfBaseAttack((void *)card);
}

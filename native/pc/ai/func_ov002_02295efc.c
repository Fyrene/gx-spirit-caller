#include "game/ov002_duel.h"

struct Self { u16 f0; u16 side : 1; u16 slot : 5; u16 rest : 10; };

extern int Ov002_CountFittingSlotsOf(void *a, int b);
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_PassesAttackRestrictions(int side, int slot, int mode);
extern int Ov002_AiCompareBoards(int arg0);
int Ov002_AiUsesCard6376(struct Self *self) {
    int side = self->side;
    int index = (1 - side) & 1;
    if (Ov002_CountFittingSlotsOf(self, 1 - side) + gOv002_Duel.players[index].handCount == 0) return 0;
    if (gOv002_Duel.players[index].lifePoints <= 0xb54) {
        if (Ov002_CanStillEnterBattlePhase(side) != 0) return 1;
    }
    if (Ov002_PassesAttackRestrictions(self->side, self->slot, 1) == 0) return 1;
    return Ov002_AiCompareBoards(self->side) <= 0;
}

#include "tests.h"

int test_Ov002_AiUsesCard6376(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard6376((void *)card);
}

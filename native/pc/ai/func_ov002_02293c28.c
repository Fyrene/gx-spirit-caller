#include "card_stats.h"
#include "game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side : 1; } Card;

extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
int func_ov002_02293c28(Card *self) {
    _Alignas(16) Ov002CardStats out;
    int limit = 0;
    int i;
    if (Ov002_CanStillEnterBattlePhase(self->side) == 0) return 0;
    for (i = 0; i < 5; i++) {
        if (data_ov002_022cf16c.players[self->side & 1].slots[i].card.id != 0 && data_ov002_022cf16c.players[self->side & 1].slots[i].value == 0) {
            limit = limit > Ov002_GetSlotAttack(self->side, i) ? limit : Ov002_GetSlotAttack(self->side, i);
        }
    }
    for (i = 0; i < 5; i++) {
        if (Ov002_EffectFitsSlot(self, 1 - self->side, i) != 0) {
            Ov002_ComputeCardStats(1 - self->side, i, &out);
            if (data_ov002_022cf16c.players[(1 - self->side) & 1].slots[i].value == 0) {
                if (out.attack >= limit && out.defense < limit) return 1;
            } else {
                if (out.defense >= limit && out.attack < limit) return 1;
            }
        }
    }
    return 0;
}

#include "tests.h"

int test_func_ov002_02293c28(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return func_ov002_02293c28((void *)card);
}

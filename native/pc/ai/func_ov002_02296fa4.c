#include "game/ov002_duel_bytes.h"
/* Ov002_AiUsesMagicalBlast: side-selected table lookup (gOv002_Duel
 * row + Ov002_ComputeEffectLifePointChanges's local[side]) gates two Ov002_CountActiveCardsOf
 * threshold checks (0x1964, 0x1982).
 */
#include "../../../src/overlay002/ov002_core.h"

extern void Ov002_ComputeEffectLifePointChanges(void *p, int *out);
extern int Ov002_CountActiveCardsOf(int a, int b, int c);

typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
} Ov002_02296fa4_Arg;

int Ov002_AiUsesMagicalBlast(Ov002_02296fa4_Arg *p, int unused1) {
    (void)unused1;
    int local[2];
    int inv;
    int val;

    Ov002_ComputeEffectLifePointChanges(p, local);
    inv = 1 - p->side;
    val = *(int *)(gOv002_Duel + (inv & 1) * 0x868) + local[inv];
    if (val <= 0) {
        return 1;
    }

    if (Ov002_CountActiveCardsOf(p->side, 0x1964, -1) != 0) {
        return 1;
    }

    return Ov002_CountActiveCardsOf(p->side, 0x1982, -1) != 0;
}

#include "tests.h"

int test_Ov002_AiUsesMagicalBlast(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMagicalBlast((void *)card, 0);
}

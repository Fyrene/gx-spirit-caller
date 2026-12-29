#include "game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountTributesForSummon(int side, int card, int flag);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_AiFindPreferredTribute(int side, int arg);
int Ov002_AiWantsOpponentForTribute(Self *self, int unused1) {
    (void)unused1;
    unsigned int i;
    if (Ov002_CountTributesForSummon(1 - self->side, 0, 1) > 0) {
        if (!((gOv002_Duel.players[self->side & 1].slots[11].flags >> 17) & 1)) {
            i = 0;
            if (i < gOv002_Duel.players[self->side & 1].handCount) do {
                unsigned int id = gOv002_Duel.players[self->side & 1].hand[i].id;
                if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 && Ov002_CountFreeMonsterZones(self->side) != 0) {
                    Ov002CardWord *p = &gOv002_Duel.players[self->side & 1].hand[i];
                    int n = Ov002_GetHandCardLevel(self->side, p->index * 2 + p->player);
                    if (n >= 7) {
                        if (Ov002_AiFindPreferredTribute(self->side, 1) >= 0) return 1;
                    } else if (n >= 5) return 1;
                }
                i++;
            } while (i < gOv002_Duel.players[self->side & 1].handCount);
        }
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiWantsOpponentForTribute(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiWantsOpponentForTribute((void *)card, 0);
}

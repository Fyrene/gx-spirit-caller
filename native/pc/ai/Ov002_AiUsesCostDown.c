#include "game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_AiAcceptAnyCostDownDiscard(void);

static int allow_discard(int player, int zone, int index)
{
    (void)player;
    (void)zone;
    (void)index;
    return Ov002_AiAcceptAnyCostDownDiscard();
}

extern int Ov002_AiPickDiscard(int side, int (*predicate)(int, int, int), int flag, int mode);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_AiFindPreferredTribute(int side, int arg);
int Ov002_AiUsesCostDown(Self *self) {
    int excluded;
    int i;

        if (!((gOv002_Duel.players[self->side & 1].slots[11].flags >> 17) & 1)) {
            excluded = Ov002_AiPickDiscard(self->side, allow_discard, 1, 1);
            if (excluded < 0) return 0;
            i = 0;
            if ((unsigned)i < gOv002_Duel.players[self->side & 1].handCount) do {
                int id = gOv002_Duel.players[self->side & 1].hand[i].id;
                if (i != excluded && Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 && Ov002_CountFreeMonsterZones(self->side) != 0) {
                    Ov002CardWord *p = &gOv002_Duel.players[self->side & 1].hand[i];
                    int n = Ov002_GetHandCardLevel(self->side, p->index * 2 + p->player);
                    if (n >= 7) {
                        if (Ov002_AiFindPreferredTribute(self->side, 1) >= 0) return 1;
                    } else if (n >= 5) return 1;
                }
                i++;
            } while ((unsigned)i < gOv002_Duel.players[self->side & 1].handCount);
        }
    return 0;
}

#include "tests.h"

int test_Ov002_AiUsesCostDown(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCostDown((void *)card);
}

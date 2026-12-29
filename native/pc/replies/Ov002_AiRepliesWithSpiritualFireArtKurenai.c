#include "game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short b0 : 1; unsigned short rest : 15; };

extern int Ov002_GetFittingSlotsInCurrentMode(void *arg0);
extern int Ov002_AiPickSlotByScore(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_AiScoreByBaseAttack(int player, int idx);

int Ov002_AiRepliesWithSpiritualFireArtKurenai(struct Self *self) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(self);
    int result = Ov002_AiPickSlotByScore(self->b0, mask, Ov002_AiScoreByBaseAttack);
    if (result >= 0) {
        int value = Ov002_GetSlotBaseAttack(self->b0, result);
        if (gOv002_Duel.players[(1 - self->b0) & 1].lifePoints <= value)
            return 1;
    }
    return 0;
}


#include "tests.h"

int test_Ov002_AiRepliesWithSpiritualFireArtKurenai(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithSpiritualFireArtKurenai((void *)card);
}

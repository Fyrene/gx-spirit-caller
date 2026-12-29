struct Self {
    unsigned short id;
    unsigned short b0 : 1;
};
extern char gOv002_Chain[];
extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateWithDistinctChainIds(void *a, int b);

int Ov002_CanActivateAccumulatedFortune(struct Self *self, int b)
{
    if (*(int *)(gOv002_Chain + 0x484) + 1 < 4)
        return 0;
    if (Ov002_CanActivateWithDistinctChainIds(self, b)) {
        return *(unsigned int *)(gOv002_Duel_DeckCount + (self->b0 & 1) * 0x868) >= 2;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateAccumulatedFortune(void *card, void *context)
{
    return Ov002_CanActivateAccumulatedFortune(card, context != 0);
}

#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int gOv002_Duel_DeckCount[];

struct Ov002PackedSelf2 {
    unsigned short f0;
    unsigned short b0 : 1;
};

int Ov002_CanActivateSummonWithGraveCopyAndDeck(struct Ov002PackedSelf2 *self, void *arg1) {
    int b0;
    if (Ov002_FindLastInGraveById(self->b0, self->f0) < 0) {
        return 0;
    }
    b0 = self->b0;
    if (Ov002_CanRemoveFromGrave(b0, b0) == 0) {
        return 0;
    }
    if (*(int *)((char *)gOv002_Duel_DeckCount + (self->b0 & 1) * 0x868) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone((void *)self, arg1) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateSummonWithGraveCopyAndDeck(void *card, void *context)
{
    return Ov002_CanActivateSummonWithGraveCopyAndDeck(card, context);
}

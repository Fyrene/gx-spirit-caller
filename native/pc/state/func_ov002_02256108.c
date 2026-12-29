extern int Ov002_CountActiveCards(int);
extern void Ov002_QueueReverseDecks(int arg0);
#include "game/ov002_duel.h"

int Ov002_RecheckConvulsionOfNature(void)
{
    int active = Ov002_CountActiveCards(0x1510) > 0;
    if ((u32)active == ((gOv002_Duel.flags >> 2) & 1)) {
        return 0;
    }
    Ov002_QueueReverseDecks(active);
    return 1;
}

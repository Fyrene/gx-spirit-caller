extern int Ov002_CountActiveCards(int);
extern void Ov002_QueueReverseDecks(int arg0);
#include "game/ov002_duel.h"

int func_ov002_02256108(void)
{
    int active = Ov002_CountActiveCards(0x1510) > 0;
    if ((u32)active == ((data_ov002_022cf16c.flags >> 2) & 1)) {
        return 0;
    }
    Ov002_QueueReverseDecks(active);
    return 1;
}

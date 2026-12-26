#include "duel.h"

extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCardId(int side,int slot);

int Ov002_CountEnabledCardsWithCounter(int side,int id,int counter)
{
    int monster=Card_IsMonster(id);
    int count=0;
    for (int index=monster ? 0 : 5;index<=(monster ? 4 : 10);++index) {
        if (Ov002_GetSlotCardId(side,index)!=id) continue;
        const Ov002Slot *slot=&data_ov002_022cf16c.players[side&1].slots[index];
        u32 flags=slot->flags;
        u32 enabled=slot->active & ~((flags>>6)&1u) & ~(((flags>>1)|(flags>>2))&1u);
        if (enabled && slot->counter==(u32)counter) ++count;
    }
    return count;
}

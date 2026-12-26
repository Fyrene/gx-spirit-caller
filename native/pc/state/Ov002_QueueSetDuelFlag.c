#include "game/ov002_duel.h"
extern void Ov002_QueueCommand(u16, u16, u16, u16);

extern void Ov002_SetDuelFlag(int bit, int set);

void Ov002_QueueSetDuelFlag(int bit, int val)
{
    if ((u32)val == ((data_ov002_022cf16c.flags >> bit) & 1))
        return;
    Ov002_SetDuelFlag(bit, val);
    Ov002_QueueCommand(9, (unsigned short)bit, (unsigned short)val, 0);
}

#include "request.h"
extern int Card_IsMonster(u32 a);
extern int Card_IsToken(u32 a);
extern int func_02030808(u32 a);

int func_ov002_0226c708(int a, int b, int c) {
    int idx = b + c;
    if (a != data_ov002_022cf16c.requestPlayer || idx > 4)
        return 0;
    const Ov002Slot *slot = &data_ov002_022cf16c.players[a & 1].slots[idx];
    u32 id = slot->card.id;
    if (!id || !slot->active)
        return 0;
    if (Card_IsMonster(id) == 0)
        return 0;
    if (Card_IsToken(id) != 0)
        return 0;
    return (func_02030808(id) != 0) ? 0x800 : 0;
}

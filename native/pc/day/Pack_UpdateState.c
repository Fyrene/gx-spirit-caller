#include "day.h"

void Pack_UpdateState(int player)
{
    int i;
    u32 mask;
    u32 now = SysWork_GetDay();
    SysWork_GetTime();
    mask = PackShop_GetPacksOnSale();
    if (player <= 0) return;
    i = player - 1;
    if (!(mask & (1 << i))) return;
    SavedPack *pack = &gSave.packs[i];
    switch (pack->state) {
    case 0:
        pack->state = 4;
        pack->stock = 0x32;
        pack->firstDay = now;
        Pack_DrawRarities(i + 1);
        if (i >= 4) pack->newMark = 1;
        break;
    case 4:
        pack->state = 3;
        break;
    case 3:
        if (now - pack->firstDay >= 0xe) pack->state = 2;
        if (now - pack->firstDay >= 0x1c) pack->state = 1;
        break;
    case 2:
        if (now - pack->firstDay >= 0x1c) pack->state = 1;
        break;
    }
}

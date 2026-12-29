#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"
void Ov002_ListCardsForAncientTelescope(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int i = 0;
    int p = 1 - player;
    char *base = (char *)gOv002_Duel + (p & 1) * 0x868;
    for (; (unsigned int)i < *(unsigned int *)(base + 0x10) && i < 5; i++) {
        Ov002_AddToCardList(p, 13, i);
    }
}

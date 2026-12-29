#include "game/ov002_duel_bytes.h"
#include <string.h>
static int turn_player(void) { int side; memcpy(&side, gOv002_Duel + 0x1cec, sizeof side); return side; }
#include "../../../src/overlay002/ov002_core.h"
extern char gOv002_Duel_SlotActive[];
extern int Ov002_CanTribute(int a, int, int);

int Ov002_FitsSlotEctoplasmer(void *card, int side, int idx) {
    (void)card;
    if (Ov002_CanTribute(turn_player(), side, idx) == 0) return 0;
    char *row = gOv002_Duel_SlotActive + (side & 1) * 0x868;
    return *(unsigned short *)(row + idx * 0x14) != 0;
}

#include "fits.h"

int fit_Ov002_FitsSlotEctoplasmer(void *card, int side, int slot)
{
    return Ov002_FitsSlotEctoplasmer(card, side, slot);
}

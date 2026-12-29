#include "game/ov002_duel.h"
#include <stddef.h>
extern int gOv002_PlayerTypes[];
extern u32 gOv002_LinkState;
_Static_assert(offsetof(Ov002Duel, turnPlayer) == 0x1cec && offsetof(Ov002Duel, linked) == 0x1d0c,
               "EUR control flags");

/* The signed four-bit counter is shared with the command queue. Use
 * the actual word label instead of a cast to a pointer-bearing D016C. */
int Ov002_IsAdjustedLinkBalancePositive(void) {
    Ov002Duel *duel = &gOv002_Duel;
    int flag = duel->linked && gOv002_PlayerTypes[duel->turnPlayer] == 2;
    int value = (gOv002_LinkState >> 15) & 15;
    if (value >= 8)
        value -= 16;
    return flag + value > 0;
}

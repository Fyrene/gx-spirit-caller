#include "game/ov002_duel.h"
#include <stddef.h>
extern int data_ov002_022cd744[];
extern u32 data_ov002_022cdc68;
_Static_assert(offsetof(Ov002Duel, turnPlayer) == 0x1cec && offsetof(Ov002Duel, linked) == 0x1d0c,
               "EUR control flags");

/* The signed four-bit counter is shared with the command queue. Use
 * the actual word label instead of a cast to a pointer-bearing D016C. */
int func_ov002_021b1cf0(void) {
    Ov002Duel *duel = &data_ov002_022cf16c;
    int flag = duel->linked && data_ov002_022cd744[duel->turnPlayer] == 2;
    int value = (data_ov002_022cdc68 >> 15) & 15;
    if (value >= 8)
        value -= 16;
    return flag + value > 0;
}

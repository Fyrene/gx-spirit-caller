#include "summon.h"
/* func_ov002_02281a74: call a helper with a function-pointer literal
 * argument, bail if negative; else take the card of the player's hand
 * at the result and forward its id through a
 * (unsigned short) cast to a second sink. */
#include "game/ov002_duel.h"

/* 02281a20 accepts every card. The original ignores all callback arguments. */
static int accept_card(int side, int zone, int index) {
    (void)side;
    (void)zone;
    (void)index;
    return 1;
}
extern int func_ov002_0228d544(int arg0, int (*fn)(int, int, int), int a, int b);
extern int func_ov002_0227c678(int arg0, int one, int field);

int func_ov002_02281a74(int arg0) {
    int result;
    Ov002CardWord *slot;
    result = func_ov002_0228d544(arg0, accept_card, 1, 1);
    if (result < 0)
        return 0;
    slot = &data_ov002_022cf16c.players[arg0 & 1].hand[result];
    return func_ov002_0227c678(arg0, 1, (unsigned short)slot->id) == 0;
}

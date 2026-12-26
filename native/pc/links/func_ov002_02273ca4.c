#include "game/ov002_selection.h"

#include "game/ov002_duel.h"
extern int func_ov002_02271ab4(void);
extern void func_ov002_021d7a1c(int player, int match);

int func_ov002_02273ca4(void) {
    unsigned int state = data_ov002_022cd300.phase;
    if (state == 0)
        goto do_mutate;
    if (state != 0xf)
        goto shared;
    goto state_f;

do_mutate:
    data_ov002_022cd300.phase = 0xa;

shared: {
    int r = func_ov002_02271ab4();
    if (r != 1)
        return r;
    data_ov002_022cd300.phase = 0xf;
    return 0;
}

state_f: {
    u32 player = data_ov002_022cd300.player;
    Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
    if (p->handCount <= 1)
        goto return_one;
    {
        u32 combined = p->hand[0].player + 2 * p->hand[0].index;
        func_ov002_021d7a1c((int)player, (combined == data_ov002_022cd300.index) ? 1 : 0);
    }
    return 0;
}
return_one:
    return 1;
}

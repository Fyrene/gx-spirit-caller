#include "game/ov002_selection.h"

#include "game/ov002_duel.h"
extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_DiscardHandCardAsCost(int player, int match);

int Ov002_PaySummonCostCard6476(void) {
    unsigned int state = gOv002_Selection.phase;
    if (state == 0)
        goto do_mutate;
    if (state != 0xf)
        goto shared;
    goto state_f;

do_mutate:
    gOv002_Selection.phase = 0xa;

shared: {
    int r = Ov002_ChooseSummonTributes();
    if (r != 1)
        return r;
    gOv002_Selection.phase = 0xf;
    return 0;
}

state_f: {
    u32 player = gOv002_Selection.player;
    Ov002Player *p = &gOv002_Duel.players[player & 1];
    if (p->handCount <= 1)
        goto return_one;
    {
        u32 combined = p->hand[0].player + 2 * p->hand[0].index;
        Ov002_DiscardHandCardAsCost((int)player, (combined == gOv002_Selection.index) ? 1 : 0);
    }
    return 0;
}
return_one:
    return 1;
}

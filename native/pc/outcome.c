/* 021b0388. The argument passed by 021b04c8 is a side, never an address.
 * Preserve the original precedence and the early write to over. */
#include "outcome.h"

int func_ov002_021b0388(int player)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    const Ov002Player *other = &duel->players[(1 - player) & 1];
    const Ov002Player *own = &duel->players[player & 1];

    if (other->unk20) return 2;
    if (own->unk20) return 0;
    if (func_ov002_021b025c(player)) return 3;
    if (func_ov002_021b02f0(player)) return 4;
    if (func_ov002_021b4054(duel->turnPlayer, 11, 0x151e, 5)) {
        duel->over = 1;
        return Ov002_CountMonsters(player) > 0 ? 6 : 0;
    }
    if (func_ov002_021b4054(player, 11, 0x169c, 1)) return 7;
    if (own->unk28) return 8;
    if (other->lifePoints == 0) return 1;
    if (duel->turnCount >= (u32)(duel->timeUpTurn + 4) && own->lifePoints > other->lifePoints)
        return 9;
    return 0;
}

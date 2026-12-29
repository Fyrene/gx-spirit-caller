/* 021b0388. The argument passed by 021b04c8 is a side, never an address.
 * Preserve the original precedence and the early write to over. */
#include "outcome.h"

int Ov002_EvaluatePlayerWinResult(int player)
{
    Ov002Duel *duel = &gOv002_Duel;
    const Ov002Player *other = &duel->players[(1 - player) & 1];
    const Ov002Player *own = &duel->players[player & 1];

    if (other->failedDraw) return 2;
    if (own->failedDraw) return 0;
    if (Ov002_HasExodiaInHand(player)) return 3;
    if (Ov002_HasCompleteDestinyBoard(player)) return 4;
    if (Ov002_SlotHasEffectKind(duel->turnPlayer, 11, 0x151e, 5)) {
        duel->over = 1;
        return Ov002_CountMonsters(player) > 0 ? 6 : 0;
    }
    if (Ov002_SlotHasEffectKind(player, 11, 0x169c, 1)) return 7;
    if (own->matchWinCard) return 8;
    if (other->lifePoints == 0) return 1;
    if (duel->turnCount >= (u32)(duel->timeUpTurn + 4) && own->lifePoints > other->lifePoints)
        return 9;
    return 0;
}

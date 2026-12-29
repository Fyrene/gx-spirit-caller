#include "summon.h"
/* Ov002_AiHasDiscardCandidate: call a helper with a function-pointer literal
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
extern int Ov002_AiPickDiscard(int arg0, int (*fn)(int, int, int), int a, int b);
extern int Ov002_AiShouldKeepCard(int arg0, int one, int field);

int Ov002_AiHasDiscardCandidate(int arg0) {
    int result;
    Ov002CardWord *slot;
    result = Ov002_AiPickDiscard(arg0, accept_card, 1, 1);
    if (result < 0)
        return 0;
    slot = &gOv002_Duel.players[arg0 & 1].hand[result];
    return Ov002_AiShouldKeepCard(arg0, 1, (unsigned short)slot->id) == 0;
}

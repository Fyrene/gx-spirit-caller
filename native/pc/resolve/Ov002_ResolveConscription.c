#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
/* Ov002_ResolveConscription: opponent (1-self->player) per-player guard chain.
 * If cf17c[opp*0x868] is 0, bail. Else pull slot id from
 * cf16c[opp*0x868+0x260], run several guard predicates, and dispatch to
 * one of three tail actions depending on which guards pass. Every path
 * shares a single "return 0" epilogue. */
#include "../../../src/overlay002/ov002_core.h"

extern int Card_IsMonster(int a);
extern int Card_CanBeNormalSummoned(int a);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_IsCardVisible(int a, int b, int c);
extern int Ov002_CanSpecialSummonCard(int player, int id);
extern void Ov002_QueueShowTargetAtDeckTop(int a);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int a);
extern void Ov002_QueueSetPlayerFlag(int a0, int a1, int a2);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);

int Ov002_ResolveConscription(Ov002Effect *self)
{
    unsigned int opp = (1 - self->player) & 1;

    if (*(int *)((char *)gOv002_Duel_DeckCount + opp * 0x868) == 0) {
        goto end;
    }

    {
        int slotId = ((Ov002CardWord *)(gOv002_Duel + opp * 0x868 + 0x260))->id;

        if (Ov002_IsCardVisible(1 - self->player, 0xd, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(1 - self->player);
        }
        Ov002_QueueShowTargetAtDeckTop(1 - self->player);

        if (Card_IsMonster(slotId) != 0
            && Card_CanBeNormalSummoned(slotId) != 0
            && Ov002_CanSpecialSummonCard(self->player, slotId) != 0) {
            if (Ov002_CountFreeMonsterZones(self->player) != 0
                && Ov002_CanSpecialSummon(self->player) != 0) {
                Ov002_StartSpecialSummonAskPosition(self->player,
                    gOv002_Duel + (((1 - self->player) & 1) * 0x868) + 0x260, 1, 0);
                goto end;
            }
            Ov002_SendDeckTopToGrave(1 - self->player, 1, 1);
            goto end;
        }
        Ov002_QueueMoveCopyDeckToHand(1 - self->player,
            (Ov002CardWord *)(gOv002_Duel + (((1 - self->player) & 1) * 0x868) + 0x260), 0);
        Ov002_QueueSetPlayerFlag(1 - self->player, 2, 1);
    }
end:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveConscription)

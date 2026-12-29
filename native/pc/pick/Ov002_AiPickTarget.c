#include "target.h"
#include "game/ov002_duel.h"

extern int gOv002_AiState;

extern int Ov002_AiGetTargetMask(TargetFilter fn);
extern void Ov002_RecordSelectedAction(int, int, int, int);
extern void Ov002_ClearSelectionAction(void);
extern int Ov002_AiShouldKeepCard(int, int, int);
extern int Card_GetDeckLimit(int id);
extern int Ov002_AiIsPriorityCard(int, int);
/* The unsigned division helper returns the remainder in the high word. */
extern unsigned long long _u32_div_f(u32, u32);
extern u32 Ov002_Random(u32);
extern int Ov002_AiPickSlotByScore(int, u32, int (*)(int, int));
extern int Ov002_AiPickRandomSlot(int, u32);
extern int Ov002_AiPickPriorityOrStrongSlot(int, u32, int);
extern int Ov002_AiPickWeakNonPrioritySlot(int, u32);
extern int Ov002_AiPickExpendableSlot(int, u32, int);
extern int Ov002_AiPickDiscard(int, TargetFilter, int, int);
extern int Ov002_AiScoreCreatureSwapTarget(int, int);
extern int Ov002_AiScorePatricianTarget(int, int);
extern int Ov002_AiScoreLowAttackSlot(int, int);
extern int Ov002_AiScoreByHandLevel(int, int);
extern int Ov002_AiScoreOpposingHandCard(int, int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountInHand(int, int);
extern int Ov002_FindInHandById(int, int);
void Ov002_AiPickTarget(int player, int kind, TargetFilter callback) {
    int id;
    u32 mask;
    int slot, other;
    gOv002_AiState = player;
    gOv002_Duel.selectionPlayer = player;
    mask = Ov002_AiGetTargetMask(callback);
    switch (kind) {
    case 1:
        other = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(other, slot, 0, 11);
            return;
        }
        slot = Ov002_AiPickExpendableSlot(player, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    case 2:
    case 0x15dc:
    case 0x16d3:
    case 0x1888:
        slot = Ov002_AiPickDiscard(player, callback, 1, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, 11, slot, 11);
            return;
        }
        break;
    case 3:
        slot = Ov002_AiPickDiscard(player, callback, 0, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, 11, slot, 11);
            return;
        }
        break;
    case 0x139c:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScorePatricianTarget);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    case 0x1544:
    case 0x15f3:
        other = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 1);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(other, slot, 0, 11);
            return;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    case 0x142a:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreCreatureSwapTarget);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    case 0x12dc:
        other = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(other, slot, 0, 11);
            return;
        }
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreLowAttackSlot);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    case 0x1578:
    case 0x16df:
    case 0x1764:
        other = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(other, slot, 0, 11);
            return;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    case 0x15e8:
    case 0x18d9:
        slot = Ov002_AiPickHandCardByScore(player, callback, Ov002_AiScoreByHandLevel);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, 11, slot, 11);
            return;
        }
        break;
    case 0x1678:
    case 0x1889:
        slot = Ov002_AiPickHandCardByStats(player, callback, 1, 1);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, 11, slot, 11);
            return;
        }
        break;
    case 0x1324:
    case 0x132b:
    case 0x1462:
    case 0x14ab:
    case 0x14e8:
    case 0x1509:
    case 0x150d:
    case 0x1546:
    case 0x1928:
    case 0x1a70:
        other = 1 - player;
        slot = Ov002_AiPickHandCardByScore(other, callback, Ov002_AiScoreOpposingHandCard);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(other, 11, slot, 11);
            return;
        }
        break;
    case 0x198d: {
        Ov002CardWord *card;
        Ov002Player *state;

        u32 i = 0;
        if (i < gOv002_Duel.players[player & 1].handCount) {
            state = &gOv002_Duel.players[player & 1];
            card = state->hand;
            do {
                id = card->id;
                if (Ov002_AiShouldKeepCard(player, 1, id & 0xffff) == 0 && Card_GetDeckLimit(id) >= 3 &&
                    Ov002_AiIsPriorityCard(id, 0) == 0) {
                    Ov002_RecordSelectedAction(player, 11, i, 11);
                    return;
                }
                i++;
                card++;
            } while (i < state->handCount);
        }
        Ov002_ClearSelectionAction();
        return;
    }
    case 0x198e: {
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiCountInfernoRecklessSummonChoices);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, 11);
            return;
        }
        break;
    }
    case 0x1a31:
        slot = Ov002_AiPickHandCardByScore(player, callback, Ov002_AiScoreByHandLevel);
        if (Ov002_CountFaceUpCardsOf(player, 0x190b))
            slot = Ov002_CountInHand(player, 0x1917);
        if (Ov002_CountFaceUpCardsOf(player, 0x160a))
            slot = Ov002_FindInHandById(player, 0x1620);
        if (slot >= 0 && callback(player, 11, slot)) {
            Ov002_RecordSelectedAction(player, 11, slot, 11);
            return;
        }
        break;
    }
    {
        int pass;
        for (pass = 0; pass < 2; pass++) {
            u32 i;
            Ov002Player *state;
            int side = player ^ (pass == 0);
            state = &gOv002_Duel.players[side & 1];
            u32 index = Ov002_Random(state->handCount);
            for (i = 0; i < state->handCount; i++) {
                index = _u32_div_f(index + 1, state->handCount) >> 32;
                if (callback(side, 11, index)) {
                    Ov002_RecordSelectedAction(side, 11, index, 11);
                    return;
                }
            }
        }
    }
    other = 1 - player;
    slot = Ov002_AiPickRandomSlot(other, mask);
    if (slot >= 0) {
        Ov002_RecordSelectedAction(other, slot, 0, 11);
        return;
    }
    slot = Ov002_AiPickRandomSlot(player, mask);
    if (slot < 0)
        return;
    Ov002_RecordSelectedAction(player, slot, 0, 11);
}

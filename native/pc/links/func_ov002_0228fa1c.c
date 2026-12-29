#include "slot_selection.h"
#include "effects/effects.h"
#include "list_owner.h"

extern int gOv002_AiState;
extern unsigned int Card_GetLevel(int id);
extern int Card_IsFusion(int unused0);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int level);
extern void Ov002_RecordSelectedAction(int bit0, int val5, int val8, int flag);
extern void Ov002_ClearSelectionAction(void);
extern int Ov002_AiPickPriorityOrStrongSlot(int player, u32 mask, int flag);
extern int Ov002_AiPickExpendableSlot(int player, u32 mask, int flag);
extern int Ov002_AiPickWeakNonPrioritySlot(int player, u32 mask);
extern int Ov002_AiPickMaskedMonsterByStats(int player, u32 mask, int attack, int defense);
extern int Ov002_AiPickSlotByScore(int arg0, u32 mask, int (*callback)(int,int));
extern int Ov002_AiPickRandomSlot(int a, u32 mask);
extern int Ov002_AiFindLevelUpCard(int player, int idx);
extern int Ov002_AiScoreCard6808Target(int player, int slot);
extern int Ov002_AiScoreByBaseAttack(int player, int idx);
void Ov002_AiPickFilteredEffectTarget(int player, int card, PcFit *cb)
{
    int mask;
    int slot, other;
    PcTrigger *owner = pc_list_owner();
    int result = Ov002_GetSlotMaskWhere(owner, cb);
    gOv002_AiState = player;
    mask = result;
    gOv002_Duel.selectionPlayer = player;
    switch (card) {
    case 0x140b:
    case 0x15a3:
    case 0x1927:
    case 0x1957:
        switch(card) {
        case 0x1927: {
            int i;
            int shift;
            const Ov002Slot *slots = gOv002_Duel.players[player].slots;
            shift = player << 4;
            for (i = 0; i < 5; i++, shift++) {
                if ((mask & (1u << shift)) && (slots[i].flags & (3u << 22)) &&
                    Card_GetLevel(slots[i].card.id) <= 4) {
                    Ov002_RecordSelectedAction(player, i, 0, 11); return;
                }
            }
            break;
        }
        case 0x140b: {
            int shift = player << 4;
            int i = 0;
            for (; i < 5; i++, shift++) {
                if ((mask & (1u << shift)) && Ov002_CountListableCards(player, card, Ov002_GetSlotLevel(player, i))) {
                    Ov002_RecordSelectedAction(player, i, 0, 11); return;
                }
            }
            break;
        }
        case 0x15a3: {
            const Ov002Slot *slots = gOv002_Duel.players[player].slots;
            int shift = player << 4;
            for (int i = 0; i < 5; i++, shift++) {
                if ((mask & (1u << shift)) && Card_IsFusion(slots[i].card.id) == 0) {
                    Ov002_RecordSelectedAction(player, i, 0, 11); return;
                }
            }
            break;
        }
        case 0x1957: {
            int shift = (player << 4) + 5;
            int i = 5;
            for (; i < 10; i++, shift++) {
                if (mask & (1u << shift)) {
                    Ov002_RecordSelectedAction(player, i, 0, 11); return;
                }
            }
            break;
        }
        }
        /* fall through */
    case 0x1:
    case 0x123b:
    case 0x12c5:
    case 0x13a8:
    case 0x13fc:
    case 0x14c5:
    case 0x14e4:
    case 0x158c:
    case 0x164b:
    case 0x167d:
    case 0x169b:
    case 0x16a0:
    case 0x1702:
    case 0x1708:
    case 0x1713:
    case 0x1715:
    case 0x1753:
    case 0x179b:
    case 0x17e1:
    case 0x180e:
    case 0x1835:
    case 0x187e:
    case 0x188c:
    case 0x18ca:
    case 0x1941:
    case 0x19a5:
    case 0x19b5:
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
    case 0x1a61:
    case 0x1aa0:
    case 0x1aa3:
    case 0x1b1e:
    case 0x1b1f:
        other = 1-player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 0);
        if (slot >= 0) { Ov002_RecordSelectedAction(other, slot, 0, 11); return; }
        slot = Ov002_AiPickExpendableSlot(player, mask, 0);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x1147:
    case 0x11f0:
    case 0x1254:
    case 0x12e3:
    case 0x1436:
    case 0x1470:
    case 0x15df:
    case 0x1711:
    case 0x1738:
    case 0x179f:
    case 0x17b8:
    case 0x17ea:
    case 0x17f2:
    case 0x1878:
    case 0x192e:
    case 0x1a35:
        other = 1-player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 1);
        if (slot >= 0) { Ov002_RecordSelectedAction(other, slot, 0, 11); return; }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x1327:
    case 0x1623:
    case 0x1719:
    case 0x17ec:
    case 0x1aa6:
        other = 1-player;
        slot = Ov002_AiPickPriorityOrStrongSlot(other, mask, 0);
        if (slot >= 0) { Ov002_RecordSelectedAction(other, slot, 0, 11); return; }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0xfff:
    case 0x1391:
    case 0x151e:
        slot = Ov002_AiPickMaskedMonsterByStats(player, mask, 1, 0);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x140a:
    case 0x1476:
    case 0x148a:
        other = 1-player;
        slot = Ov002_AiPickMaskedMonsterByStats(other, mask, -1, -1);
        if (slot >= 0) { Ov002_RecordSelectedAction(other, slot, 0, 11); return; }
        slot = Ov002_AiPickMaskedMonsterByStats(player, mask, 1, 1);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x17f5:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiFindLevelUpCard);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x1a98:
        /* 0229036c reloads the owner after the mask callbacks. */
        if (pc_list_owner()->target_slots[2]) { Ov002_ClearSelectionAction(); return; }
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreCard6808Target);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x1855:
    case 0x1929:
    case 0x1abb:
    case 0x1af7:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreByBaseAttack);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    case 0x1768:
    case 0x1928:
    case 0x192a:
    case 0x1a9a:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiIsPreviousOpposingLinkTarget);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
        break;
    }
    other = 1-player;
        slot = Ov002_AiPickRandomSlot(other, mask);
        if (slot >= 0) { Ov002_RecordSelectedAction(other, slot, 0, 11); return; }
        slot = Ov002_AiPickRandomSlot(player, mask);
        if (slot >= 0) { Ov002_RecordSelectedAction(player, slot, 0, 11); return; }
}

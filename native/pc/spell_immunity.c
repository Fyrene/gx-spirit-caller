#include "chain.h"
#include <stddef.h>
extern LegacyEvents gOv002_Chain;
_Static_assert(offsetof(LegacyEvents,immunity_blocked)==0x5c4,"immunity state");
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CountEnabledLinksFromPlayer(int, int, int, int);
extern int Ov002_IsEffectMonsterInSlot(int, int);
extern int Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_IsFieldSpell(int);

int Ov002_GetSpellImmunityMask(int self, int idx) {
    int id = Ov002_GetSlotCardId(self, idx);
    int result = 0;
    if (id == 0) return 0;
    if (idx >= 5) return 0;
    if (gOv002_Chain.immunity_blocked != 0) return 0;
    const Ov002Slot *slot=&gOv002_Duel.players[self&1].slots[idx];
    if (!slot->active) return 0;
    if (!(slot->flags & ((1u<<6) | 6u))) {
        switch (id) {
        case 0x12a8:
        case 0x13cd:
        case 0x1706:
        case 0x1709:
            if (Ov002_IsFieldSpell(0x10f4) != 0) {
                if (!(slot->flags & (1u<<6))) return 3;
            }
            break;
        case 0x164e:
        case 0x1742:
        case 0x17d1:
        case 0x17d3:
            return 3;
        case 0x1814:
        case 0x181a:
            result |= 2;
            break;
        }
    }
    if (Ov002_CountEnabledLinksFromPlayer(self, idx, 0x1693, self) != 0) result |= 2;
    if (Ov002_CountEnabledLinksFromPlayer(self, idx, 0x1693, 1-self) != 0) result |= 1;
    if (Ov002_IsEffectMonsterInSlot(self, idx) == 0) {
        if (Ov002_CountActiveCards(0x1667) != 0) return 3;
        if (Ov002_CountActiveCardsOf(self, 0x17a1, -1) != 0) result |= 2;
        if (Ov002_CountActiveCardsOf(1-self, 0x17a1, -1) != 0) result |= 1;
    }
    return result;
}

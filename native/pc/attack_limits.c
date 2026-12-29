/* 021bdde0. Keep both reads of flags across effect predicates. */
#include "duel.h"
struct Global { char pad[0x28]; int turn; };
extern struct Global gOv002_Battle;
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_IsFieldSpell(int);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_CountMonsters(int);
extern int Ov002_SlotHasEffectKind(int, int, int, int);
extern int Ov002_CountEffectiveSlotLinksById(int, int, int);
extern int Ov002_CountSlotEffects(int, int, int);
extern int Ov002_GetSlotEffectValue(int, int, int);
extern int Ov002_CountOccupiedAttachments(int, int);
extern int Ov002_CountInGrave(int, int);
int Ov002_HasNoAttacksLeft(int a, int b) {
    const Ov002Slot *slot = &gOv002_Duel.players[a & 1].slots[b];
    u32 f = slot->flags;
    if (((f >> 22) & 1) == 0) return 0;
    if (((f >> 23) & 1) == 0) {
        { u32 w = slot->active; if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            switch (Ov002_GetSlotCardId(a,b)) {
            case 0x174f: if (Ov002_IsFieldSpell(0x10f4) == 0) break;
                /* fall through */
            case 0x1411: case 0x170a: case 0x1723: case 0x18b9: case 0x18fc: case 0x1a62: return 0;
            case 0x14dc: case 0x1aec: case 0x1aed:
                if (Ov002_SlotHasEffect(a,b,Ov002_GetSlotCardId(a,b))) return 0;
                break;
            case 0x14d5: if (Ov002_CountMonsters(1-a)) return 0; break;
            case 0x19f8:
                if (Ov002_CountMonsters(1-a)) {
                    const Ov002CardWord *p = &slot->card;
                    if (gOv002_Battle.turn == p->index * 2 + p->player) return 0;
                }
                break;
            }
        }
        } if (Ov002_SlotHasEffectKind(a,b,0x16cb,4)) return 0;
        if (Ov002_CountEffectiveSlotLinksById(a,b,0x1661)) return 0;
        if (Ov002_SlotHasEffect(a,b,0x18cb)) return 0;
        if (Ov002_SlotHasEffect(a,b,0x19ab)) return 0;
    }
    if (Ov002_SlotHasEffect(a,11,0x15ff)) return 0;
    if (Ov002_GetSlotCardId(a,b) == 0x18a6 && Ov002_SlotHasEffect(a,11,0x195b)) {
        int n = Ov002_CountSlotEffects(a,b,0x18a6);
        return n >= Ov002_GetSlotEffectValue(a,b,0x195b);
    }
    f = slot->flags;
    { u32 w = slot->active; if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
        switch (Ov002_GetSlotCardId(a,b)) {
        case 0x1505: case 0x1644: case 0x1958:
            return Ov002_GetSlotEffectValue(a,b,0x1505) == 0;
        case 0x186c: {
            int n = Ov002_CountSlotEffects(a,b,0x186c);
            return n >= Ov002_CountOccupiedAttachments(a,b) + 1;
        }
        case 0x19c1: {
            int n = Ov002_CountSlotEffects(a,b,0x19c1);
            return n >= Ov002_CountInGrave(a,0x19c1) + 1;
        }
        case 0x1a4e:
            if (Ov002_GetSlotEffectValue(a,b,0x1505) == 0) return 1;
            return (u32)Ov002_CountSlotEffects(a,b,0x1a4e) >= slot->counter;
        case 0x1a79:
            if (slot->counter) return 0;
            break;
        }
    }
    } return 1;
}

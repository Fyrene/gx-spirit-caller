#include "duel.h"
extern int Ov002_CountEffectiveSlotLinksById(int arg0, int arg1, int arg2);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int a, int b, int extra);
extern int Ov002_HasFaceUpToon(int player);
extern int Ov002_HasNoLightDarkOrWindMonsterFaceUp(int a);
extern int Ov002_IsFieldSpell(int arg0);
extern int Ov002_PassesDirectAttackRestrictions(int a, int b);
extern int Ov002_GetTrapImmunityMask(int a, int b);
extern int Ov002_GetSlotAttack(int a, int b);
int Ov002_GetDirectAttackEffectMode(int a, int b, int c) {
    const Ov002Slot *source = &gOv002_Duel.players[a&1].slots[b];
    const Ov002Slot *opposing = gOv002_Duel.players[(1-a)&1].slots;
    int state = Ov002_GetTrapImmunityMask(a,b);
    int id;
    if (Ov002_PassesDirectAttackRestrictions(a,b) == 0) return 0;
    if (Ov002_CountEffectiveSlotLinksById(a,b,0x1561) != 0) return 2;
    if (Ov002_CountEffectiveSlotLinksById(a,b,0x1852) != 0) return 2;
    if ((state & 2) <= 0) {
        if (Ov002_SlotHasEffect(a,11,0x17fd) != 0) return 2;
    }
    id = Ov002_GetSlotCardId(a,b);
    if (id == 0x14fe && c != 0) {
        unsigned int v = source->flags;
        unsigned int h = source->active;
        if ((h & ~((v>>6)&1)) & ~(((v>>1)|(v>>2))&1)) return 2;
    }
    if (id == 0x1a79) {
        unsigned int v = source->flags;
        unsigned int h = source->active;
        if ((h & ~((v>>6)&1)) & ~(((v>>1)|(v>>2))&1)) {
            if (source->counter != 0) return 0;
        }
    }
    if (Ov002_SlotHasEffect(a,11,0x15ff) != 0) return 0;
    if (c != 0) {
        unsigned int v = source->flags;
        unsigned int h = source->active;
        if ((h & ~((v>>6)&1)) & ~(((v>>1)|(v>>2))&1)) {
            switch (id) {
            case 0x14fe: return 2;
            case 0x1129: case 0x1133: case 0x1134: case 0x114c: case 0x118e:
            case 0x1221: case 0x13b2: case 0x13b3: case 0x1597: case 0x1598:
            case 0x182d: case 0x1a52: case 0x1aaf: return 1;
            case 0x1563: case 0x1564: case 0x1565: case 0x1566:
                if (Ov002_HasFaceUpToonWorld(a) == 0) break;
                /* fall through */
            case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
                if (Ov002_HasFaceUpToon(1-a) == 0) return 1;
                break;
            case 0x1295:
                if (Ov002_SlotHasEffect(a,b,0x1295) != 0) return 1;
                break;
            case 0x138b:
                if (Ov002_HasNoLightDarkOrWindMonsterFaceUp(1-a) != 0) return 1;
                break;
            case 0x15ba: {
                int other = 1-a;
                int i;
                int clear = 1;
                const Ov002Slot *s = opposing + 5;
                for (i=5; i<=10; i++,s++) {
                    if (s->card.id != 0) { clear=0; break; }
                }
                if (clear != 0) {
                    int j;
                    int ok;
                    const Ov002Slot *q = opposing;
                    ok=1;
                    for (j=0; j<=4; j++,q++) {
                        if (q->card.id != 0) {
                            if (q->active == 0 || Ov002_GetSlotAttack(other,j) < 0x640) { ok=0; break; }
                        }
                    }
                    if (ok != 0) return 1;
                }
                break;
            }
            case 0x1705:
                if (Ov002_IsFieldSpell(0x10f4) != 0) return 1;
                break;
            case 0x1701: case 0x1747: {
                int i;
                int clear=1;
                const Ov002Slot *s = opposing + 5;
                for (i=5; i<=10; i++,s++) {
                    if (s->card.id != 0) { clear=0; break; }
                }
                if (clear == 0) break;
            }
            /* fall through */
            case 0x186d:
                if (Ov002_CountMonstersWithFilters(1-a,0,1) == 0) return 1;
                break;
            case 0x1a01:
                if (Ov002_CountSpellsAndTrapsWithFilters(a,0,1,1) != 0) return 1;
                break;
            case 0x1a08: {
                int i;
                int other=1-a;
                int ok=1;
                const Ov002Slot *s = opposing;
                for (i=0; i<=4; i++,s++) {
                    if (s->card.id != 0) {
                        if (s->active == 0 || Ov002_GetSlotAttack(other,i) <= Ov002_GetSlotAttack(a,b)) { ok=0; break; }
                    }
                }
                if (ok != 0) return 1;
                break;
            }
            case 0x1a41: {
                int i;
                int clear=1;
                const Ov002Slot *s = opposing + 5;
                for (i=5; i<10; i++,s++) {
                    if (s->card.id != 0) { clear=0; break; }
                }
                if (clear != 0) return 1;
                break;
            }
            case 0x1af1: {
                if (!opposing[4-b].card.id && !opposing[9-b].card.id) return 1;
                break;
            }
            }
        }
    }
    if (Ov002_SlotHasEffect(a,b,0x13ab) != 0) return 1;
    if (Ov002_SlotHasEffect(a,b,0x15cf) != 0) return 1;
    if (Ov002_SlotHasEffect(a,b,0x169b) != 0) return 1;
    if (Ov002_SlotHasEffect(a,b,0x16a3) != 0) return 1;
    if (Ov002_SlotHasEffect(a,b,0x17aa) != 0) return 1;
    if (Ov002_SlotHasEffect(a,b,0x1893) != 0) return 1;
    if (Ov002_SlotHasEffect(a,b,0x1a13) != 0) return 1;
    if (Ov002_CountEffectiveSlotLinksById(a,b,0x1759) != 0) return 1;
    if (Ov002_CountEffectiveSlotLinksById(a,b,0x165d) != 0) return 1;
    return 0;
}

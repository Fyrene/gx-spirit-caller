#include "game/ov002_duel.h"

extern struct { char pad0[0x48c]; u16 *cur; int unknown490; unsigned int start; u16 q[0x80]; char pad1[0x114]; unsigned int count; } gOv002_Chain;
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_MatchFusionMaterialSlot(int a, int b, int c);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_CanRemoveSlotFromPlay(int self, int arg1, int unused2);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_MatchFusionMaterialCard(int a, int b);
extern int Ov002_FindFreeMonsterZone(int a);
extern int Ov002_IsZoneUsable(int a, int b);
int Ov002_GetFieldOrGraveFusionAction(int player, int kind, int idx) {
    int r4;
    int n;
    Ov002CardWord *w;
    int id; int i; unsigned int start; unsigned int cnt;
    n = kind + idx;
    if (n <= 4) {
        if (Ov002_GetSlotCardId(player, n) == 0) return 0;
        w = &gOv002_Duel.players[player & 1].slots[n].card;
        r4 = w->index * 2 + w->player;
        if (Ov002_IsSlotProhibited(player, n) != 0) return 0;
        if (Ov002_MatchFusionMaterialSlot(player, n, 0) == 0) return 0;
        if (Ov002_IsUnaffectedBySpell(player, n, 0) != 0) return 0;
        if (Ov002_CanRemoveSlotFromPlay(player, n, *gOv002_Chain.cur) == 0) return 0;
    } else if (kind == 14) {
        w = &gOv002_Duel.players[player & 1].grave[idx];
        id = w->id;
        r4 = w->index * 2 + w->player;
        if (Ov002_IsCardProhibited(id, r4) != 0) return 0;
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    cnt = gOv002_Chain.count;
    i = 0;
    if ((unsigned)i < cnt) {
        start = gOv002_Chain.start;
        do {
            if (r4 == gOv002_Chain.q[(start + i) & 0x7f]) return 0;
            i++;
        } while ((unsigned)i < cnt);
    }
    if (Ov002_FindFreeMonsterZone(player) < 0 && gOv002_Chain.count == 0) {
        if (n > 4) return 0;
        if (Ov002_IsZoneUsable(player, n) == 0) return 0;
    }
    return 0x800;
}

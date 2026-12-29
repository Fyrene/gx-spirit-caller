#include "game/ov002_duel.h"

struct State { char pad[0x494]; u32 start; u16 entries[128]; char gap[0x114]; u32 count; };

extern struct State gOv002_Chain;
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_IsZoneUsable(int, int);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsSlotProhibited(int, int);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_MatchFusionMaterialCard(int arg0, int arg1);
extern int Ov002_MatchFusionMaterialSlot(int arg0, int arg1, int arg2);
int Ov002_GetHandOrFieldFusionAction(int a, int b, int c)
{
    int key;
    int pos = b + c;
    int id;
    int i;
    u32 start;
    u32 count;
    Ov002CardWord *p;
    if (pos <= 4) {
        if (Ov002_GetSlotCardId(a, pos) == 0) return 0;
        p = &gOv002_Duel.players[a & 1].slots[0].card;
        p = (Ov002CardWord *)((char *)p + pos * 0x14);
        key = p->index * 2 + p->player;
        if (Ov002_IsSlotProhibited(a, pos) != 0) return 0;
        if (Ov002_MatchFusionMaterialSlot(a, pos, 0) == 0) return 0;
        if (Ov002_IsUnaffectedBySpell(a, pos, 0) != 0) return 0;
    } else if (b == 11) {
        p = gOv002_Duel.players[a & 1].hand;
        p += c;
        id = p->id;
        key = p->index * 2 + p->player;
        if (Ov002_IsCardProhibited(id, key) != 0) return 0;
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    count = gOv002_Chain.count;
    i = 0;
    if ((unsigned)i < count) {
        start = gOv002_Chain.start;
        do {
        if (key == gOv002_Chain.entries[(start + i) & 0x7f]) return 0;
            i++;
        } while ((unsigned)i < count);
    }
    if (Ov002_FindFreeMonsterZone(a) < 0 && gOv002_Chain.count == 0) {
        if (pos > 4) return 0;
        if (Ov002_IsZoneUsable(a, pos) == 0) return 0;
    }
    return 0x800;
}

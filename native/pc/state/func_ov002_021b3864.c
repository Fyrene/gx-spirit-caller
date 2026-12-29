#include "game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int a, int b);

u16 Ov002_FindActiveLinkSourceByFlag5(int arg0, int arg1, int arg2, int arg3) {
    int player = arg0 & 1;
    u16 v = gOv002_Duel.players[player].slots[arg1].chain;
    if (v != 0) {
        do {
            Ov002Node *e = &gOv002_Duel.nodes[v];
            u16 next = e->next;
            if (e->kind >= 6) {
                int val = e->pair;
                int lo, hi;
                hi = (val >> 8) & 0xff;
                lo = val & 0xff;
                if (arg2 == Ov002_GetSlotCardId(lo, hi)) {
                    u32 fl = gOv002_Duel.players[lo & 1].slots[hi].flags;
                    u32 h = gOv002_Duel.players[lo & 1].slots[hi].active;
                    if ((h & ~((fl >> 6) & 1)) & ~(((fl >> 1) | (fl >> 2)) & 1)) {
                        if ((u32)arg3 == ((fl >> 5) & 1)) {
                            return val;
                        }
                    }
                }
            }
            v = next;
        } while (v != 0);
    }
    return 0xffff;
}

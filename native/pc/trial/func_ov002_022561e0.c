#include "summon.h"
#include "effect_walk.h"
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_DestroySlotByCardId(int, int, int, int);
int Ov002_RecheckReaperDestruction(void) {
    Ov002Duel *d = &gOv002_Duel;
    if ((d->flags & 1) && d->battleStep < 9)
        return 0;
    for (int i = 0; i < 2; ++i) {
        int player = d->turnPlayer ^ i;
        for (int j = 0; j <= 4; j++) {
            const Ov002Slot *slot = &d->players[player & 1].slots[j];
            int id = Ov002_GetSlotCardId(player, j);
            if (id == 0x1596 || id == 0x1598) {
                u32 flags = slot->flags;
                if (slot->active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                    if (Ov002_FindSlotNodeWhere(player, j, Ov002_IsReaperTargetingNode, 0)) {
                        Ov002_DestroySlotByCardId(player, j, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

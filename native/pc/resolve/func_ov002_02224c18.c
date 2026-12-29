#include "game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 bit0:1; u16 field5:5; u16 rest:10; };
struct Context { int player; char pad[0x18]; int index; };

extern struct Context gOv002_Battle;

extern int Ov002_RunCanActivateTest(void *arg0, void *arg1);
extern int Ov002_TryAddSlotEffect(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
int Ov002_ResolveLinkSelfToBattleSlot(struct Ov002Self *self, void *arg1) {
    if ((gOv002_Duel.flags & 1)) return 0;
    if (!((gOv002_Duel.flags >> 1) & 1)) return 0;
    if (Ov002_RunCanActivateTest(self, arg1) != 2) return 0;
    if (gOv002_Duel.players[gOv002_Battle.player & 1].slots[gOv002_Battle.index].card.id) {
        Ov002_TryAddSlotEffect(self, gOv002_Battle.player, gOv002_Battle.index, (u16)((u8)self->bit0 | ((u8)self->field5 << 8)), 8, 0);
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveLinkSelfToBattleSlot, 0)

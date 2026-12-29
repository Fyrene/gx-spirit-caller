#include "game/ov002_duel.h"

struct State { int pad; int player; int pad2[6]; int idx; };
struct Self { unsigned short x; unsigned short player:1; unsigned short rest:15; };
extern struct State gOv002_Battle;
extern int gOv002_PlayerTypes[];
extern unsigned char gOv002_Chain[];

extern int Ov002_AskYesNo(int x);
extern int Ov002_DestroySlot(void *, int, int);
extern int Ov002_DestroySlotToDeckOrExtra(void *, int, int);
int Ov002_ResolveMysticSwordsmanLV6(struct Self *self) {
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80: {
        Ov002Slot *slot = gOv002_Duel.players[gOv002_Battle.player & 1].slots;
        slot += gOv002_Battle.idx;
        if (slot->card.id == 0) return 0;
        if (gOv002_Battle.player != slot->card.player) {
            gOv002_Duel.dialogResult = 0;
        } else if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x137);
        }
        return 0x7f;
    }
    case 0x7f:
        if (gOv002_Duel.dialogResult) {
            Ov002_DestroySlotToDeckOrExtra(self, gOv002_Battle.player, gOv002_Battle.idx);
        } else {
            Ov002_DestroySlot(self, gOv002_Battle.player, gOv002_Battle.idx);
        }
        break;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMysticSwordsmanLV6)

#include "game/ov002_duel.h"

struct State { int pad; int player; int pad2[6]; int idx; };
struct Self { unsigned short x; unsigned short player:1; unsigned short rest:15; };
extern struct State gOv002_Battle;
extern int data_ov002_022cd744[];
extern unsigned char data_ov002_022ce288[];

extern int Ov002_AskYesNo(int x);
extern int Ov002_DestroySlot(void *, int, int);
extern int func_ov002_021de528(void *, int, int);
int Ov002_ResolveMysticSwordsmanLV6(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80: {
        Ov002Slot *slot = data_ov002_022cf16c.players[gOv002_Battle.player & 1].slots;
        slot += gOv002_Battle.idx;
        if (slot->card.id == 0) return 0;
        if (gOv002_Battle.player != slot->card.player) {
            data_ov002_022cf16c.dialogResult = 0;
        } else if (data_ov002_022cd744[self->player] == 1) {
            data_ov002_022cf16c.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x137);
        }
        return 0x7f;
    }
    case 0x7f:
        if (data_ov002_022cf16c.dialogResult) {
            func_ov002_021de528(self, gOv002_Battle.player, gOv002_Battle.idx);
        } else {
            Ov002_DestroySlot(self, gOv002_Battle.player, gOv002_Battle.idx);
        }
        break;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMysticSwordsmanLV6)

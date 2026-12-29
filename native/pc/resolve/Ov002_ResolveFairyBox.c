#include "game/ov002_duel.h"

struct Ov002Self;
extern int Ov002_AskForCoinChoice(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_TryAddSlotEffect(struct Ov002Self *, int, int, u16, u16, u16);
extern void Ov002_RequestCoinToss(int, int, int, int);

extern char gOv002_Chain[];
extern int gOv002_Battle[];
extern int gOv002_PlayerTypes[];

struct Input {
    u16 a;
    u16 player:1, slot:5, kind:6, rest:4;
    u16 b:2, blocked:1, c:3, id:9, d:1;
    char pad[14];
    int value;
};
int Ov002_ResolveFairyBox(struct Input *self) {
    int slot, player;
    if (self->blocked) return 0;
    slot = self->slot;
    player = self->player;
    if (self->id != (gOv002_Duel.players[player & 1].slots[slot].card.index * 2 + gOv002_Duel.players[player & 1].slots[slot].card.player)) return 0;
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (self->kind != 0x12) return 0;
        if (self->value == 0) return 0;
        if (gOv002_Battle[0] == player) return 0;
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(player, slot, 1, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.replyValues[1]) {
            Ov002_TryAddSlotEffect((struct Ov002Self *)self, gOv002_Battle[0], gOv002_Battle[7], (u16)((u8)player | ((u8)slot << 8)), 7, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveFairyBox)

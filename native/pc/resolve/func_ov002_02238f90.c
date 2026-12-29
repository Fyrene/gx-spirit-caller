#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 row:5; u16 pad:10; u16 pad2:6; u16 field:9; u16 pad3:1; };
struct node; struct Node;

extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Card_IsToken(int);
extern int Ov002_GetSlotCardId(int, int);
extern void Ov002_QueueRemoveSlotEffect(int, int, int, int);
extern void Ov002_QueueSetSlotCounter(int, int, int);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int Ov002_ResolveCopyTargetCardId(struct Self *self) {
    int player = self->player;
    int row = self->row;
    int value;
    int side;
    int slot;
    if (self->field != gOv002_Duel.players[player & 1].slots[row].card.index * 2 + gOv002_Duel.players[player & 1].slots[row].card.player) return 0;
    if (gOv002_Duel.players[player & 1].slots[row].active == 0) return 0;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
        value = Ov002_GetTargetSlot((struct node *)self, 0);
        side = (unsigned char)value;
        slot = (unsigned char)((u16)value >> 8);
        if (Ov002_EffectStillFitsSlot(self, side, slot) != 0) {
            if (Card_IsToken(gOv002_Duel.players[side & 1].slots[slot].card.id) == 0 && self->id != Ov002_GetSlotCardId(side, slot)) {
                Ov002_QueueRemoveSlotEffect(self->player, self->row, 0xfb6, 1);
                Ov002_QueueSetSlotCounter(self->player, self->row, 0);
                value = gOv002_Duel.players[side & 1].slots[slot].card.id;
                if (self->id == value) value = Ov002_GetSlotCardId(side, slot);
                Ov002_QueueAddSlotEffect(self->player, self->row, self->id, 2, (u16)value);
            }
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveCopyTargetCardId)

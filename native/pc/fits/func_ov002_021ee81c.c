#include "game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 flag0:1;
    u16 field:5;
    u16 :10;
    u16 low:6;
    u16 value:9;
    u16 :1;
    u16 f6;
    u16 f8;
} Card021c1e44;
struct List { char pad[0x5d4]; unsigned int count; char pad2[4]; unsigned char types[1]; };
struct Item { unsigned int :9; unsigned int player:1; unsigned int index:4; unsigned int :2; unsigned int flag:1; unsigned int :15; };


extern struct List gOv002_Chain;
extern struct Item gOv002_Chain_EventDetails[];
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
int Ov002_FitsSlotOpposingSummonEvent(Card021c1e44 *self, int player, int idx) {
    unsigned int i;
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) return 0;
    if (Ov002_IsSlotUnaffectedByEffect(self, player, idx) != 0) return 0;
    if (self->f0 == 0x1518) {
        if (Ov002_GetSlotAttack(player, idx) < 0x5dc) return 0;
    }
    if (self->f8 == 0) {


        unsigned int count = gOv002_Chain.count;
        for (i = 0; i < count; i++) {
            unsigned int type = gOv002_Chain.types[i];
            switch (type) {
            case 6: case 7: case 8: {
                struct Item *item = &gOv002_Chain_EventDetails[i];
                if (player == item->player && idx == item->index) {
                    return self->flag0 != (item->flag ^ item->player);
                }
            }
            }
        }
    } else {
        return Ov002_SlotHasEffectValue(player, idx, 0x1518, self->value);
    }
    return 0;
}

#include "fits.h"

int fit_func_ov002_021ee81c(void *card, int side, int slot)
{
    return Ov002_FitsSlotOpposingSummonEvent(card, side, slot);
}

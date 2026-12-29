struct self_t { char pad[2]; unsigned short b0:1; unsigned short rest:15; };
struct subrow { char pad[0x30]; unsigned int id:13; unsigned int rest:19; };
struct entry { unsigned int low:9; unsigned int player:1; unsigned int idx:4; unsigned int flag14:1; unsigned int flag15:1; unsigned int high:16; };
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern char gOv002_Duel_BattlePosition[];
extern char gOv002_Chain[];
extern struct entry gOv002_Chain_EventDetails[];
extern int Ov002_CanTargetSlot(struct self_t *, int, int);
int Ov002_FitsSlotShadowOfEyes(struct self_t *self, int player, int idx) {
    int row = (player & 1) * 0x868;
    int col = idx * 20;
    unsigned int i;
    char *p;
    struct entry *e;
    unsigned int count;
    char *slot;
    slot = (gOv002_Duel + row);
    slot += col;
    if (((struct subrow *)slot)->id == 0) return 0;
    if (player == self->b0) return 0;
    if (idx >= 5) return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + row + col) != 0) return 0;
    if (*(unsigned short *)(gOv002_Duel_BattlePosition + row + col) == 0) return 0;
    if (Ov002_CanTargetSlot(self, player, idx) == 0) return 0;
    i = 0;
    p = gOv002_Chain;
    count = *(unsigned int *)(p + 0x5d4);
    if (i < count) {
    e = gOv002_Chain_EventDetails;
    do {
        if ((unsigned char)(*(unsigned char *)(p + 0x5dc) + 0xf8) <= 1) {
            if (player == e->player && idx == e->idx && !e->flag15 && e->flag14) return 1;
        }
        i++; p++; e++;
    } while (i < count);
    }
    return 0;
}

#include "fits.h"

int fit_Ov002_FitsSlotShadowOfEyes(void *card, int side, int slot)
{
    return Ov002_FitsSlotShadowOfEyes(card, side, slot);
}

#include "duel.h"
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
int func_ov002_02263b54(int self) {
    int k;
    for (k = 0; k < 2; k++) {
        int player = self ^ k;
        Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
        int i;

        for (i = 0; i <= 4; i++) {
            int id = Ov002_GetSlotCardId(player, i);
            unsigned flags = base->slots[i].flags;
            if ((flags >> 4) & 1) {
                unsigned value = base->slots[i].active;
                value &= ~((flags >> 6) & 1);
                unsigned other = ~(((flags >> 1) | (flags >> 2)) & 1);
                if (!(value & other)) continue;
                if (id != 0x1386 && id != 0x1387 && id != 0x1388) continue;
                {
                    Ov002CardWord card = base->slots[i].card;
                    Ov002_QueueCardActivation(player, i, card.index * 2 + card.player);
                    Ov002_SendSlotToGraveByCardId(player, i, 0, 0);
                    return 0;
                }
            }
        }
    }
    return 1;
}

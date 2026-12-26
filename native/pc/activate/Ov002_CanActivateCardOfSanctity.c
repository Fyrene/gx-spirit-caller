#include "game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4;
    u16 pad4:6; u16 field6_9:9; u16 pad5:1;
} S021ff2c8;

extern int func_ov002_021c2330(int self, int arg1, ...);
extern int func_ov002_021ff2c8(S021ff2c8 *p, int arg1);
int Ov002_CanActivateCardOfSanctity(S021ff2c8 *self) {
    int i;
    Ov002Slot *p;
    int side = self->side;
    if (data_ov002_022cf16c.players[side & 1].deckCount < 2) return 0;
    if (self->kind != 0x23) {
        p = data_ov002_022cf16c.players[side & 1].slots;
        for (i = 0; i <= 10; i++, p++) {
            if (p->card.id != 0 && self->field6_9 != p->card.index * 2 + p->card.player)
                return func_ov002_021c2330(side, i, 0) != 0;
        }
        return func_ov002_021ff2c8(self, side) != 0;
    }
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateCardOfSanctity(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCardOfSanctity(card);
}

#include "rope.h"
#include "adapter.h"

extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void func_ov002_021d7a1c(int side, int index);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void *func_ov002_021afb90(int i);
extern int func_ov002_021afbc4(void);

int Ov002_StartRopeOfLife(PcTrigger *self)
{
    int *step = &data_ov002_022ce288.first_result;
    switch (*step) {
    case 0:
        func_ov002_021e2b3c();
        ++*step;
        return 0;
    case 1:
        if (data_ov002_022cf16c.players[self->side].handCount) {
            func_ov002_021d7a1c(self->side, 0);
            return 0;
        }
        func_ov002_021e2c5c();
        ++*step;
        return 0;
    case 2: {
        RopeKeys keys;
        Ov002_ListCards(self->side, self->id, 0);
        unsigned count = rope_count(func_ov002_021afbc4());
        for (unsigned i = 0; i < count; ++i) {
            Ov002CardWord card;
            memcpy(&card, func_ov002_021afb90(i), sizeof card);
            keys.key[i] = card.index * 2 + card.player;
        }
        memcpy((unsigned char *)self + ROPE_OFFSET, keys.key, count * sizeof(u16));
        self->target_base = count;
        break;
    }
    }
    return 1;
}

GX_TRIGGER(Ov002_StartRopeOfLife)

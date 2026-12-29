#include "rope.h"
#include "adapter.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_DiscardHandCardAsCost(int side, int index);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void *Ov002_GetListCard(int i);
extern int Ov002_GetCardListCount(void);

int Ov002_StartRopeOfLife(PcTrigger *self)
{
    int *step = &gOv002_Chain.first_result;
    switch (*step) {
    case 0:
        Ov002_BeginEventGroup();
        ++*step;
        return 0;
    case 1:
        if (gOv002_Duel.players[self->side].handCount) {
            Ov002_DiscardHandCardAsCost(self->side, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        ++*step;
        return 0;
    case 2: {
        RopeKeys keys;
        Ov002_ListCards(self->side, self->id, 0);
        unsigned count = rope_count(Ov002_GetCardListCount());
        for (unsigned i = 0; i < count; ++i) {
            Ov002CardWord card;
            memcpy(&card, Ov002_GetListCard(i), sizeof card);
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

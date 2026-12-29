#include "game/ov002_duel.h"

#include "duel_trigger.h"

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3,
                                     unsigned short arg4);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueSetFieldSpell(int arg0);
int Ov002_ResolveReplaceFieldSpell(PcTrigger *self, PcTrigger *previous) {
    (void)previous;
    int side, slot;
    Ov002Player *base = &gOv002_Duel.players[self->side & 1];
    int other = 1 - self->side;
    unsigned int id = gOv002_Duel.players[other & 1].slots[10].card.id;
    Ov002CardWord *p = &base->slots[self->slot].card;
    if (self->copy != p->index * 2 + p->player)
        return 0;
    if (id && gOv002_Duel.players[other & 1].slots[10].active) {
        Ov002_DestroySlotByCardId(other, 10, 0, 0);
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (gOv002_Duel.players[side & 1].slots[slot].card.id &&
                gOv002_Duel.players[side & 1].slots[slot].active) {
                unsigned char a = self->side;
                unsigned char c = self->slot;
                Ov002_QueueAddSlotEffect(side, slot, (u16)(a | (c << 8)), 9, 0);
            }
        }
    }
    if (self->id != id)
        Ov002_QueueSetFieldSpell(self->id);
    return 0;
}

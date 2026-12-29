#include "game/ov002_duel.h"

struct Obj1074c {
    u16 id;
    u16 a:1;
    u16 index:5;
    u16 rest:10;
    u16 low:6;
    u16 value:9;
    u16 high:1;
};

extern int Ov002_CanActivateEffect(void *p, void *q);
extern int Ov002_ResolveDrawCards(struct Obj1074c *self);
int Ov002_ResolveDrawAfterActivationRecheck(struct Obj1074c *self, void *q)
{
    Ov002CardWord *entry = &gOv002_Duel.players[self->a & 1].slots[self->index].card;
    if (self->value != entry->index * 2 + entry->player) return 0;
    if (gOv002_Duel.players[self->a & 1].slots[self->index].active == 0) return 0;
    if (Ov002_CanActivateEffect(self, q) == 0) return 0;
    return Ov002_ResolveDrawCards(self);
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveDrawAfterActivationRecheck, 0)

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
extern int func_ov002_0221074c(struct Obj1074c *self);
int func_ov002_0223876c(struct Obj1074c *self, void *q)
{
    Ov002CardWord *entry = &data_ov002_022cf16c.players[self->a & 1].slots[self->index].card;
    if (self->value != entry->index * 2 + entry->player) return 0;
    if (data_ov002_022cf16c.players[self->a & 1].slots[self->index].active == 0) return 0;
    if (Ov002_CanActivateEffect(self, q) == 0) return 0;
    return func_ov002_0221074c(self);
}

#include "adapter.h"

GX_RECORDS(func_ov002_0223876c, 0)

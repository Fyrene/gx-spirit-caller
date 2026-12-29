#include "../../../src/overlay002/ov002_core.h"

struct Obj1074c {
    u16 id;
    u16 a : 1;
    u16 b : 13;
    u16 c : 1;
    u16 d : 1;
};
extern int Ov002_GetEffectDrawCount(struct Obj1074c *self);
extern int Ov002_DrawCards(int a, int b);

int Ov002_ResolveDrawCards(struct Obj1074c *self) {
    int side = self->a ^ self->c;
    int result = Ov002_GetEffectDrawCount(self);
    if (self->id == 0x19c7 || self->id == 0x1a63) {
        side = 1 - self->a;
    }
    if (result > 0) {
        Ov002_DrawCards(side, result);
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDrawCards)

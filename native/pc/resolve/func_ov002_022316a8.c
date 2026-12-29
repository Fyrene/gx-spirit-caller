#include "game/ov002_duel.h"

struct Obj1074c { u16 id; u16 a:1; u16 b:13; u16 c:1; u16 d:1; };
struct State { char pad[0x5a8]; int state; u32 value; };
extern struct State gOv002_Chain;

extern int Ov002_ResolveDrawCards(struct Obj1074c *self);
extern void Ov002_RequestChooseHandCard(int arg0, int arg1);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
int Ov002_ResolveDrawThenReturnHandCard(struct Obj1074c *self) {
    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.value = gOv002_Duel.players[self->a & 1].handCount;
        Ov002_ResolveDrawCards(self);
        return 0x7f;
    case 0x7f: {
        u32 value = gOv002_Duel.players[self->a & 1].handCount;
        if (value == 0) return 0;
        if (value <= gOv002_Chain.value) return 0;
        Ov002_RequestChooseHandCard(self->a, self->id);
        return 0x7e;
    }
    case 0x7e:
        if (gOv002_Duel.replyValues[1] != 0)
            Ov002_QueueMoveCopyHandToDeck(self->a, gOv002_Duel.replyValues[0], 0);
        return 0;
    default: return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDrawThenReturnHandCard)

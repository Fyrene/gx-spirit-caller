#include "game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int count; };
struct Self { u16 value; u16 bit:1; u16 :15; };
extern struct State gOv002_Chain;

extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int Ov002_DrawCards(int a, int b);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestChooseOtherHandCard(int arg0, int arg1, int arg2);
int Ov002_ResolveDraggedDownIntoTheGrave(struct Self *self) {
    int x = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (gOv002_Duel.players[0].handCount == 0 || gOv002_Duel.players[1].handCount == 0) return 0;
        gOv002_Chain.count = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        Ov002_RequestChooseOtherHandCard(x, self->value, 1);
        return 0x7e;
    case 0x7e:
        Ov002_DiscardHandCard((1 - x), gOv002_Duel.replyValues[0],
                              (1-x) != self->bit);
        return 0x7d;
    case 0x7d:
        if (++gOv002_Chain.count < 2) return 0x7f;
        Ov002_EndEventGroup();
        return 0x7c;
    case 0x7c:
        Ov002_BeginEventGroup();
        Ov002_DrawCards(self->bit, 1);
        Ov002_DrawCards(1-self->bit, 1);
        Ov002_EndEventGroup();
        return 0;
    default: return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDraggedDownIntoTheGrave)

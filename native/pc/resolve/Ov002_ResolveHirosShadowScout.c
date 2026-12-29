typedef unsigned int u32;
typedef int s32;
struct Input { unsigned short card; unsigned short player:1; unsigned short rest:15; };
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotEffectValue(int arg0, int arg1, int arg2);
extern s32 Ov002_FindInHand(u32 a, u32 b);
extern void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int unused2, int unused3);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int Ov002_QueueDrawCards(int a, int b, int c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveHirosShadowScout(struct Input *p) {
    int card, idx, result;
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_QueueDrawCards(1-p->player, 3, p->card);
        return 0x7f;
    case 0x7f:
        result = Ov002_SlotHasEffect(1-p->player, 0xb, p->card);
        if (!result) return 0;
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        card = Ov002_GetSlotEffectValue(1-p->player, 0xb, p->card);
        idx = Ov002_FindInHand(1-p->player, card);
        if (card > 0 && idx >= 0) {
            Ov002_DiscardHandCard((1 - p->player), idx, 1);
            Ov002_QueueUpdateEffectNodeToClear(1-p->player, 0xb, p->card, card);
            return 0x7e;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveHirosShadowScout)

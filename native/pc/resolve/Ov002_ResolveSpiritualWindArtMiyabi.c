typedef unsigned short u16;
struct Node;
struct node;
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_ReturnSlotToDeckBottom(void *a, int b, int c);

int Ov002_ResolveSpiritualWindArtMiyabi(struct Node *self)
{
    int v;
    int lo, hi;
    if (Ov002_IsTargetStillThere(self, 0, 0)) {
        v = Ov002_GetTargetSlot((struct node *)self, 0);
        lo = v & 0xff;
        hi = ((u16)v >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, lo, hi)) {
            Ov002_ReturnSlotToDeckBottom(self, lo, hi);
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSpiritualWindArtMiyabi)

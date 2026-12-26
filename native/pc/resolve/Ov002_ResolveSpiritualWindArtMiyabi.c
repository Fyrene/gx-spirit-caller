typedef unsigned short u16;
struct Node;
struct node;
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_0225764c(void *arg0, int arg1, int arg2);
extern int func_ov002_021dea04(void *a, int b, int c);

int Ov002_ResolveSpiritualWindArtMiyabi(struct Node *self)
{
    int v;
    int lo, hi;
    if (Ov002_IsTargetStillThere(self, 0, 0)) {
        v = Ov002_GetTargetSlot((struct node *)self, 0);
        lo = v & 0xff;
        hi = ((u16)v >> 8) & 0xff;
        if (func_ov002_0225764c(self, lo, hi)) {
            func_ov002_021dea04(self, lo, hi);
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSpiritualWindArtMiyabi)

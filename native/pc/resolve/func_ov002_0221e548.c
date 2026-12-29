typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff400;
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;
extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_DestroySlots(void *a, int b);
extern int Ov002_CanActivateSpecialSummonFromList(S021ff400 *p, int unused1);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
int Ov002_ResolveDestroyThenSummonFromList(S021ff400 *self, int arg1) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_DestroySlots(self, Ov002_GetFittingSlots(self))) return 0x7f;
        return 0x64;
    case 0x7f:
        if (!Ov002_CanActivateSpecialSummonFromList(self, arg1)) return 0x64;
        Ov002_ShowPrompt(self->bit0, 0x5e);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->bit0, 6, self->w0, 0);
        return 0x7d;
    case 0x7d:
        Ov002_StartSpecialSummonAskPosition(self->bit0, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x64:
        Ov002_AddPlayerEffect(self->bit0, self->w0, 1, 0);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveDestroyThenSummonFromList)

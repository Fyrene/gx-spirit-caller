typedef struct { unsigned short id; unsigned short bit0:1; unsigned short rest:15; } Self;
extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d016c;
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern int Ov002_GetHandSendCostCount(unsigned short *p);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestSendHandAsCost(int arg0, int arg1, int arg2, int arg3);
int Ov002_StartTranscendentWings(Self *self) {
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(self->bit0, 0x3a);
        Ov002_StartSlotSelection(self->bit0, self->id, Ov002_EffectFitsSlot);
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_SendSlotWithoutSourceId(self, data_ov002_022d016c.a, data_ov002_022d016c.b + data_ov002_022d016c.c);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
            return 0;
        }
    case 2:
        Ov002_RequestSendHandAsCost(self->bit0, Ov002_GetHandSendCostCount(&self->id), 0, 0);
        return 1;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartTranscendentWings)

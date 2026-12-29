typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;
extern char gOv002_Duel[];
extern char gOv002_HandCounts[];
extern void Ov002_SendHandCardToGrave(int, void *, int);
extern int Ov002_SendSlotsToGrave(void *a, int b);
extern int Ov002_GetFittingSlots(void *self);
int Ov002_ResolveSendFittingSlotsAndHandToGrave(struct Self *self) {
    int side;
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_SendSlotsToGrave(self, Ov002_GetFittingSlots(self));
        return 0x7f;
    case 0x7f:
        side = self->side;
        if (*(int *)(gOv002_HandCounts + (side & 1) * 0x868)) {
            Ov002_SendHandCardToGrave(side, gOv002_Duel + (side & 1) * 0x868 + 0x120, 0);
            return 0x7f;
        }
        side = 1 - side;
        if (*(int *)(gOv002_HandCounts + (side & 1) * 0x868)) {
            Ov002_SendHandCardToGrave(side, gOv002_Duel + (side & 1) * 0x868 + 0x120, 1);
            return 0x7f;
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSendFittingSlotsAndHandToGrave)

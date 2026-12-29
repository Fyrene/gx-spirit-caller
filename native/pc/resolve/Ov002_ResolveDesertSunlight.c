struct Ov002Self { unsigned short f0; unsigned short b0:1; unsigned short rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;
extern char gOv002_Duel[];
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern void Ov002_FlipCardByEffect(struct Ov002Self *self, int arg1, int arg2, int arg3);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveDesertSunlight(struct Ov002Self *self) {
    int i;
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        for (i = 0; i <= 4; i++) {
            if (Ov002_EffectStillFitsSlot(self, self->b0, i)) {
                char *p = gOv002_Duel + (self->b0 & 1) * 0x868 + i * 0x14;
                if (*(unsigned short *)(p + 0x38) == 0) {
                    if (*(unsigned short *)(p + 0x36) == 0)
                        Ov002_TryChangePosition(self, self->b0, i, 1, 1);
                    else
                        Ov002_FlipCardByEffect(self, self->b0, i, 1);
                } else if (*(unsigned short *)(p + 0x36) == 0) {
                    Ov002_TryChangePosition(self, self->b0, i, 0, 1);
                }
            }
        }
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDesertSunlight)

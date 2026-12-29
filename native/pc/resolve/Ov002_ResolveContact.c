struct Self {
    unsigned short id;
    unsigned short player:1;
    unsigned short rest:15;
};
struct State {
    char pad[0x5a8];
    int step;
};
extern struct State gOv002_Chain;
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_SendSlotsToGrave(void *a, int b);
extern int Ov002_GetFittingSlotsInCurrentMode(void *);
extern int Ov002_ResolveSummonNamedListChoice(struct Self *self, int unused);

int Ov002_ResolveContact(struct Self *self, int unused) {
    int result;
    if (gOv002_Chain.step == 0x80) {
        if (Ov002_CanSpecialSummon(self->player) == 0)
            return 0;
        if (Ov002_SendSlotsToGrave(self, Ov002_GetFittingSlotsInCurrentMode(self)) != 0)
            return 0x7f;
        return 0;
    }
    gOv002_Chain.step++;
    result = Ov002_ResolveSummonNamedListChoice(self, unused);
    if (result != 0)
        return result - 1;
    return 0;
}



#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveContact)

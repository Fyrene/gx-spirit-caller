typedef unsigned short u16;
struct Card { u16 f0; u16 bit0:1; u16 rest:15; };
struct State { char pad[0x5b4]; int state; };
extern struct State gOv002_Chain;
extern int Ov002_StartOptionalActivation(struct Card *self, void *arg);
extern void Ov002_RequestTributeChoice(int arg0, unsigned short arg1, int arg2);
int Ov002_StartAxeOfDespair(struct Card *self, void *arg) {
    switch (gOv002_Chain.state) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        gOv002_Chain.state = 10;
        return 0;
    }
    case 10:
        Ov002_RequestTributeChoice(self->bit0, 0xffff, 1);
        ++gOv002_Chain.state;
        return 0;
    case 11:
        return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_StartAxeOfDespair, 0)

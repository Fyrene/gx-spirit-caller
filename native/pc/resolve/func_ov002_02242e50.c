typedef unsigned short u16;
struct S0223f684 {
    u16 f0;
    u16 low : 6;
    u16 tag : 6;
    u16 kind : 2;
    u16 high : 2;
};
extern int Ov002_ChooseFieldTarget(struct S0223f684 *self, void *arg1);
int Ov002_ChooseSpiritFieldTarget(struct S0223f684 *self, void *arg1) {
    if (self->kind == 1 && self->tag == 5)
        return 1;
    switch (self->f0) {
    case 0x1503:
    case 0x1694:
        return Ov002_ChooseFieldTarget(self, arg1);
    default:
        return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseSpiritFieldTarget, 0)

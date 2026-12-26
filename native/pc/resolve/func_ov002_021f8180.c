/* func_ov002_021f8180: tag6 bitfield + helper-tail. */
struct FuncOv002021f8180Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

extern int func_ov002_021f980c(struct FuncOv002021f8180Self *self, void *arg);

int func_ov002_021f8180(struct FuncOv002021f8180Self *self, void *arg) {
    if (self->f2.tag6 == 0xf) return 1;
    return func_ov002_021f980c(self, arg);
}

#include "adapter.h"
GX_RECORDS(func_ov002_021f8180, 0)

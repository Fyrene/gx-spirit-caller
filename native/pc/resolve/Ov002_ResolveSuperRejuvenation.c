struct ce288 {
    char pad[0x5a8];
    int f5a8;
    int f5ac;
};
extern struct ce288 gOv002_Chain;
extern int Ov002_DrawCards(int a, int b);

int Ov002_ResolveSuperRejuvenation(int *p) {
    switch (gOv002_Chain.f5a8) {
    case 0x80:
        gOv002_Chain.f5ac = p[5];
        /* fall through */
    case 0x7f:
        if (gOv002_Chain.f5ac == 0) {
            return 0;
        }
        Ov002_DrawCards((unsigned)(*(unsigned short *)((char *)p + 2) << 31) >> 31, 1);
        gOv002_Chain.f5ac -= 1;
        return 0x7f;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSuperRejuvenation)

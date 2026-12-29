typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 id;
    u8 pad[22];
} Entry;

typedef struct {
    u8 pad0[0x300];
    Entry e[16];
    int pad1;
    int count;
} Data;

extern Data gOv002_Chain;

int Ov002_CanActivateWithDistinctChainIds(void *a, int b)
{
    (void)a;
    int i, j;
    if (b == 0) {
        return 0;
    }
    for (i = gOv002_Chain.count - 1; i >= 0; i--) {
        u16 v = gOv002_Chain.e[i].id;
        for (j = i - 1; j >= 0; j--) {
            if (v == gOv002_Chain.e[j].id) {
                return 0;
            }
        }
    }
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateWithDistinctChainIds(void *card, void *context)
{
    return Ov002_CanActivateWithDistinctChainIds(card, context != 0);
}

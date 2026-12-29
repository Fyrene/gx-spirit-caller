typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 pad0;
    u16 a : 1;
    u16 b : 5;
    u16 rest : 10;
} Arg;

extern u32 gOv002_Chain[];
extern u16 gOv002_DuelRequestAndReply[];
extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_DestroySlot(void *self, int player, int slot);

int Ov002_ResolveNeedleWall(Arg *p)
{
    switch (*(u32 *)((char *)gOv002_Chain + 0x5a8)) {
    case 0x80:
        Ov002_RequestDieRoll(p->a, p->b);
        return 0x7f;
    case 0x7f: {
        u32 n = *(u16 *)((char *)gOv002_DuelRequestAndReply + 0xb0);
        if (n == 6) {
            return 0x80;
        }
        Ov002_DestroySlot(p, 1 - p->a, n - 1);
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveNeedleWall)

typedef unsigned short u16;

struct Entity {
    u16 unk0;
    u16 f0 : 1;
    u16 f1 : 5;
    u16 f6 : 6;
    u16 f12 : 2;
    u16 g0 : 6;
    u16 g6 : 9;
};

struct State { unsigned char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce288;

extern void Ov002_AddPlayerEffect(int a, int b, int c, int d);
extern int func_ov002_021f4a4c(struct Entity *e, int arg);
extern int func_ov002_021fab74(struct Entity *e, int arg);

/* EUR 021f85b4 calls 021fab74 immediately before popping pc.
 * Its return register is the completion state of this callback. */
int Ov002_StartStrikeNinja(struct Entity *e, int arg)
{
    if (data_ov002_022ce288.step == 0) {
        Ov002_AddPlayerEffect(e->f0, 0x16b8, 1, e->g6);
        func_ov002_021f4a4c(e, arg);
    }
    return func_ov002_021fab74(e, arg);
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartStrikeNinja)

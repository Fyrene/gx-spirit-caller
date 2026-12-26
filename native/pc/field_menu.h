#pragma once
#include <stddef.h>

/* Shared field state used by 0229ade0 and 022a8668. */
typedef struct {
    char pad0[0x578];
    int timer;
    char space[0x9c];
    int first, second, phase, ticks, player, slot;
    int unk630, unk634;
} PcFieldMenu;
_Static_assert(offsetof(PcFieldMenu,phase)==0x620 &&
               offsetof(PcFieldMenu,unk634)==0x634 &&
               sizeof(PcFieldMenu)==0x638,"field menu layout");
void func_ov002_022a8668(PcFieldMenu *menu, int a, int b);
void func_ov002_022aacbc(PcFieldMenu *,int);

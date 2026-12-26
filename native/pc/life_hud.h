#pragma once
#include <stddef.h>

typedef struct {
    int enabled, visible, progress, first, second, unused, frames;
    int slide[2], life[2], character[2], portrait[2], timer[2];
    int delta[2], change[2], scale, mode, delay, reserved, held, countdown;
} PcLifeHud;

_Static_assert(offsetof(PcLifeHud,life) == 0x24 && offsetof(PcLifeHud,scale) == 0x54 &&
               offsetof(PcLifeHud,countdown) == 0x68, "shared duel HUD");
_Static_assert(offsetof(PcLifeHud,character)==0x2c && offsetof(PcLifeHud,portrait)==0x34 &&
               offsetof(PcLifeHud,timer)==0x3c, "portrait state");
void func_ov002_022b32c8(PcLifeHud *, int, int);
void func_ov002_022b3448(PcLifeHud *, int);
void func_ov002_022b394c(PcLifeHud *);
extern PcLifeHud data_ov002_022d1af8;
void func_ov002_022b36f0(PcLifeHud *,int,int);
void func_ov002_022b3784(PcLifeHud *, int, int, int);
void func_ov002_022b3434(PcLifeHud *, int);
void func_ov002_022b3020(PcLifeHud *, int);
void func_ov002_022b303c(PcLifeHud *, int);
void func_ov002_022b31a4(PcLifeHud *);
void func_ov002_022b35d8(PcLifeHud *, int, int);
_Static_assert(offsetof(PcLifeHud,change)==0x4c && offsetof(PcLifeHud,slide)==0x1c,"life animation slots");
void func_ov002_022b3fbc(PcLifeHud *,int);
void func_ov002_022b4588(PcLifeHud *);
void func_ov002_022b4df0(PcLifeHud *);
void func_ov002_022b50a4(PcLifeHud *);

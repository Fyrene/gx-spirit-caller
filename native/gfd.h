#pragma once
typedef unsigned int u32;
typedef struct {
    volatile u32 start,end;
    int enabled,halfSize;
    unsigned short kind,pad;
    u32 offset;
} Slot;
_Static_assert(sizeof(Slot)==24,"texture slot");
typedef struct { u32 cur; volatile u32 end; u32 base; } Heap;
typedef u32 (*TextureAlloc)(u32,u32);
typedef u32 (*PaletteAlloc)(u32,int,int);
typedef int (*FrameFree)(void);
extern Slot data_02102120[5],*data_02102104[2],*data_0210210c[5];
extern Heap data_021a08e4;
extern TextureAlloc data_021020f4;
extern PaletteAlloc data_021020fc;
extern FrameFree data_021020f8,data_02102100;
void NNS_GfdInitFrmTexVramManager(unsigned,int);
void NNS_GfdInitFrmPlttVramManager(int,int);
void NNS_GfdResetFrmTexVramState(void);
void NNS_GfdResetFrmPlttVramState(void);

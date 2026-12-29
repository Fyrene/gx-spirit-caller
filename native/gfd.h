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
extern Slot gGfdFrmTexVramRegions[5],*gGfdPairedTextureSearchOrder[2],*gGfdNormalTextureSearchOrder[5];
extern Heap gGfdFrmPlttVramState;
extern TextureAlloc gNNS_GfdTexVramAllocFunc;
extern PaletteAlloc gGfdPlttVramAlloc;
extern FrameFree gGfdFreeTexVramFunc,gGfdFreePlttVram;
void NNS_GfdInitFrmTexVramManager(unsigned,int);
void NNS_GfdInitFrmPlttVramManager(int,int);
void NNS_GfdResetFrmTexVramState(void);
void NNS_GfdResetFrmPlttVramState(void);

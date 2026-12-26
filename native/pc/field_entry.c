/* 022a57b8, 022a4874 and 022a4c90. The two field banners share
 * the background/OBJ loader and the same native affine destinations. */
#include "game/scene2d.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void *duel_file_load(const char *, int, int);
extern void duel_free(void *);
extern int func_02037208(int,int,int,int);
extern void func_ov002_0229a414(int), func_ov002_022a392c(int *);
extern void func_ov002_022a3f44(void), func_ov002_022a51cc(void);
extern void *data_ov002_022cbe10[];
extern void *data_ov002_022cbe28[6];
extern char data_ov002_022cbf50[],data_ov002_022cbf68[],data_ov002_022cbfec[],data_ov002_022cc008[];
extern unsigned char data_ov002_022d0f2c[],data_ov002_022d0fd4[],data_ov002_022d0fe4[];
extern unsigned char host_io[8192];
extern void func_0208b0f0(int *,int,int);
extern void G2x_SetBGyAffine_(uintptr_t,const int *,int,int,int,int);

static void load_tiles(void *file, int layer, int offset, int palette)
{
    BackgroundLoad load;
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = layer;
    load.tileOffset = offset;
    load.paletteOffset = palette;
    if (palette >= 0) {
        load.map = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
    }
    GraphicsLoad_Run(&load);
}

static void prepare_layer(int layer)
{
    volatile u16 *control = (volatile u16 *)(host_io + (layer == 7 ? 0x100c : 0x100e));
    *control &= ~3u;
    *control = (*control & 0x43) | (layer == 7 ? 0x5e10 : 0x5f18);
    MIi_CpuClearFast(0,layer == 7 ? G2S_GetBG2ScrPtr() : G2S_GetBG3ScrPtr(),0x800);
}

static void banner(int index, int double_layer)
{
    GXS_SetGraphicsMode(5);
    if (double_layer) prepare_layer(7);
    prepare_layer(8);
    for (int layer=double_layer ? 7 : 8; layer<=8; ++layer) {
        char path[96];
        int n;
        if (double_layer)
            n = snprintf(path,sizeof path,data_ov002_022cbf68,layer == 7 ? index : 1-index);
        else {
            if ((unsigned)index >= 6) abort();
            n = snprintf(path,sizeof path,data_ov002_022cbf50,(char *)data_ov002_022cbe10[index]);
        }
        if ((unsigned)n >= sizeof path) abort();
        void *file = duel_file_load(path,4,0);
        load_tiles(file,layer,0,0x200);
        duel_free(file);
    }
    if (!double_layer && index==3) func_02037208(0x87,-1,0,1);
    u32 options;
    memcpy(&options,(const unsigned char *)&gSave+sizeof gSave.playTime,sizeof options);
    unsigned mode = (options >> 3) & 3;
    int x = mode % 2 ? -12 : 12;
    int y = mode / 2 ? 72 : 88;
    int matrix[4];
    if (double_layer) {
        func_0208b0f0(matrix,0x1000,0x1000);
        G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fd4,matrix,128,16,-x,-y);
        func_0208b0f0(matrix,0x2000,0x2000);
        G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fe4,matrix,128,16,-x,-y);
        func_02037208(0x89,-1,0,1);
    } else {
        func_0208b0f0(matrix,0xc00,0xc00);
        G2x_SetBGyAffine_((uintptr_t)(host_io+0x1030),matrix,128,16,-x,-y);
        G2x_SetBlendAlpha_(host_io+0x1050,8,63,0,16);
        *(volatile u32 *)(host_io+0x1000) |= 8u << 8;
    }
}

void func_ov002_022a57b8(int *state, unsigned mode, int index)
{
    state[0] = mode;
    state[1] = index;
    state[2] = state[3] = 0;
    switch (mode) {
    case 1: func_ov002_022a392c(state); break;
    case 2: func_ov002_022a3f44(); break;
    case 3: banner(index,0); break;
    case 4: banner(index,1); break;
    case 6: case 7: case 8: case 9: func_ov002_022a51cc(); break;
    case 5: {
        char path[96];
        if (*(int *)(data_ov002_022d0f2c+0xc8)) func_ov002_0229a414(0);
        if ((unsigned)index>=6 ||
            (unsigned)snprintf(path,sizeof path,data_ov002_022cbfec,
                               (char *)data_ov002_022cbe28[index])>=sizeof path) abort();
        void *file = duel_file_load(path,4,0);
        load_tiles(file,9,0xc980,-1);
        load_tiles(file,4,0x4780,-1);
        duel_free(file);
        break;
    }
    case 10: {
        void *file = duel_file_load(data_ov002_022cc008,4,0);
        load_tiles(file,9,0xb980,-1);
        duel_free(file);
        func_02037208(0x57,-1,0,1);
        break;
    }
    }
}

#include "life_hud.h"
extern char data_ov002_022ccb8c[], data_ov002_022ccba8[];

/* 022b3784. The file handle is a pointer, not part of the saved HUD. */
void func_ov002_022b3784(PcLifeHud *hud, int side, int value, int mode)
{
    if (!value) return;
    if ((unsigned)side >= 2) abort();
    hud->change[side] = value;
    hud->mode = mode;
    hud->scale = 256;
    if (mode != 4) hud->delta[side] = value;
    if (mode != 5) {
        void *file = duel_file_load(mode ? data_ov002_022ccba8 : data_ov002_022ccb8c,4,0);
        BackgroundLoad load;
        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x4780;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        duel_free(file);
    }
    switch (mode) {
    case 1: case 2: func_02037208(0x39,-1,0,1); break;
    case 3: func_02037208(0x4b,-1,0,1); break;
    case 0: func_02037208(0x40,-1,0,1); break;
    }
}

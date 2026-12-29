#include "field_draw.h"
/* 022a57b8, 022a4874 and 022a4c90. The two field banners share
 * the background/OBJ loader and the same native affine destinations. */
#include "game/scene2d.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void *duel_file_load(const char *, int, int);
extern void duel_free(void *);
extern int Sound_PlayEffect(int,int,int,int);
extern void Ov002_SetCardTextView(int);
extern void Ov002_HideDuelStatus(void);
extern void *gOv002_PhaseBannerNames[];
extern void *gOv002_BannerPictureNames[6];
extern char gOv002_PhaseBannerPathFormat[],gOv002_TurnBannerPathFormat[],gOv002_BannerPicturePathFormat[],gOv002_LevelUpBannerPath[];
extern unsigned char gOv002_DuelScene[],gOv002_SubBg2Transform[],gOv002_SubBg3Transform[];
extern unsigned char host_io[8192];
#include <nitro/fx_mtx.h>

static void load_tiles(void *file, int layer, int offset, int palette)
{
    GraphicsLoadRequest load;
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
            n = snprintf(path,sizeof path,gOv002_TurnBannerPathFormat,layer == 7 ? index : 1-index);
        else {
            if ((unsigned)index >= 6) abort();
            n = snprintf(path,sizeof path,gOv002_PhaseBannerPathFormat,(char *)gOv002_PhaseBannerNames[index]);
        }
        if ((unsigned)n >= sizeof path) abort();
        void *file = duel_file_load(path,4,0);
        load_tiles(file,layer,0,0x200);
        duel_free(file);
    }
    if (!double_layer && index==3) Sound_PlayEffect(0x87,-1,0,1);
    unsigned mode = pc_field_layout();
    int x = mode % 2 ? -12 : 12;
    int y = mode / 2 ? 72 : 88;
    struct Mtx22 matrix;
    if (double_layer) {
        MTX_SetScale22_(&matrix,0x1000,0x1000);
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform,&matrix,128,16,-x,-y);
        MTX_SetScale22_(&matrix,0x2000,0x2000);
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform,&matrix,128,16,-x,-y);
        Sound_PlayEffect(0x89,-1,0,1);
    } else {
        MTX_SetScale22_(&matrix,0xc00,0xc00);
        G2x_SetBGyAffine_((uintptr_t)(host_io+0x1030),&matrix,128,16,-x,-y);
        G2x_SetBlendAlpha_(host_io+0x1050,8,63,0,16);
        *(volatile u32 *)(host_io+0x1000) |= 8u << 8;
    }
}

void Ov002_StartDuelBannerMode(PcFieldSequence *state, unsigned mode, int index)
{
    if (mode==1 || mode==2) {
        pc_open_round(state,mode,index,pc_close_board_effect);
        return;
    }
    state->state = mode;
    state->index = index;
    state->step = state->timer = 0;
    switch (mode) {
    case 3: banner(index,0); break;
    case 4: banner(index,1); break;
    case 6: case 7: case 8: case 9: Ov002_HideDuelStatus(); break;
    case 5: {
        char path[96];
        if (*(int *)(gOv002_DuelScene+0xc8)) Ov002_SetCardTextView(0);
        if ((unsigned)index>=6 ||
            (unsigned)snprintf(path,sizeof path,gOv002_BannerPicturePathFormat,
                               (char *)gOv002_BannerPictureNames[index])>=sizeof path) abort();
        void *file = duel_file_load(path,4,0);
        load_tiles(file,9,0xc980,-1);
        load_tiles(file,4,0x4780,-1);
        duel_free(file);
        break;
    }
    case 10: {
        void *file = duel_file_load(gOv002_LevelUpBannerPath,4,0);
        load_tiles(file,9,0xb980,-1);
        duel_free(file);
        Sound_PlayEffect(0x57,-1,0,1);
        break;
    }
    }
}

#include "life_hud.h"
extern char gOv002_LifeChangeMode0Path[], gOv002_LifePointLossDigitsPath[];

/* 022b3784. The file handle is a pointer, not part of the saved HUD. */
void Ov002_StartLifePointChange(PcLifeHud *hud, int side, int value, int mode)
{
    if (!value) return;
    if ((unsigned)side >= 2) abort();
    hud->change[side] = value;
    hud->mode = mode;
    hud->scale = 256;
    if (mode != 4) hud->delta[side] = value;
    if (mode != 5) {
        void *file = duel_file_load(mode ? gOv002_LifePointLossDigitsPath : gOv002_LifeChangeMode0Path,4,0);
        GraphicsLoadRequest load;
        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x4780;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        duel_free(file);
    }
    switch (mode) {
    case 1: case 2: Sound_PlayEffect(0x39,-1,0,1); break;
    case 3: Sound_PlayEffect(0x4b,-1,0,1); break;
    case 0: Sound_PlayEffect(0x40,-1,0,1); break;
    }
}

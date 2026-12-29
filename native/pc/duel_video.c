#include "duel_video.h"
#include "geometry_buffer.h"
#include "game/scene2d.h"
#include "script_player.h"
#include "texture_queue.h"
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/g2d.h>
#include <stdlib.h>
#include <string.h>
extern void G2x_SetPlaneBrightness(volatile u16 *, int, int);
extern void Card_ClearNewMarks(void);
extern unsigned char host_io[8192], host_oam[2048], host_palette[2048], host_vram[0xa4000];
extern unsigned char gOv002_DuelSpriteOamManager[], gOv002_BoardOamManager[];

static void control(unsigned offset, unsigned keep, unsigned set) {
    unsigned value;
    memcpy(&value, host_io + offset, 4);
    value = (value & keep) | set;
    memcpy(host_io + offset, &value, 4);
}

int Ov002_InitDuelGraphics(void) {
    host_io[0x305] |= 0x80;
    G2x_SetPlaneBrightness((volatile u16 *)(host_io + 0x50), 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)(host_io + 0x1050), 0x3f, -16);
    MIi_CpuClearFast(0xc0, host_oam, 0x400);
    MIi_CpuClearFast(0xc0, host_oam + 0x400, 0x400);
    memset(host_palette, 0, sizeof host_palette);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    memset(host_vram, 0, sizeof host_vram);
    GX_DisableBankForLCDC();
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetGraphicsMode(1, 0, 1);
    control(0x540, 0, 2);
    control(0, ~0x1f00u, 0x100);
    host_io[8] = (host_io[8] & ~3) | 2;
    GX_DispOn();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    control(0x1000, ~0x1f00u, 0x1000);
    control(0x1000, 0xffcfffef, 0x200010);
    Layer_SetSpriteMapping(9, 2);
    control(0x1000, ~0u, 0x10000);
    NNS_G2dInitOamManagerModule();
    if (!NNS_G2dGetNewOamManagerInstance(gOv002_DuelSpriteOamManager, 0, 128, 0, 32, 0) ||
        !NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 128, 0, 32, 1))
        abort();
    Text_LoadHalfWidthFonts(0x24);
    Text_SetLanguage(gSave.language);
    pc_bind_duel_tables(gSave.language);
    if (!ScriptPlayer_Init() || !ScriptPlayer_SetOption(2, 1) || !ScriptPlayer_SetObjectLimit(3, 112))
        abort();
    Object3d_Init(112);
    if (!TextureVram_Init(3, 0x10, 0x18000, 0, 0x3000))
        abort();
    pc_geometry_begin();
    VBlank_SetCallback(Ov002_ApplyDuelTransformsOnVBlank);
    Card_ClearNewMarks();
    return 1;
}

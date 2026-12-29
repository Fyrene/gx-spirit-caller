/* EUR field transition routines. The background matrices live in four
 * adjacent native shadow buffers, transferred separately at VBlank. */
#include "field_draw.h"
#include "life_hud.h"
#include "board_message.h"
#include "rotation.h"
#include "game/scene2d.h"
#include <nitro/fx_mtx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern u8 host_io[8192], host_palette[2048];
extern char gOv002_SurrenderNoticePath[], gOv002_TimeNotice0Path[], gOv002_ExtraNoticePath[], gOv002_SuddenNoticePath[];
extern unsigned char gOv002_MainBg2Transform[], gOv002_MainBg3Transform[], gOv002_SubBg2Transform[],
    gOv002_SubBg3Transform[];
int Vram_ResetBgBanks(void), Vram_ResetObjBanks(void);
void G2x_SetPlaneBrightness(volatile u16 *, int, int);
void MTX_ScaleApply22(int *, int *, int, int);
#define H(offset) (*(volatile u16 *)(host_io + (offset)))
#define W(offset) (*(volatile u32 *)(host_io + (offset)))

static void planes(int engine, unsigned enable, unsigned disable) {
    volatile u32 *display = (volatile u32 *)(host_io + 4096 * engine);
    *display = (*display & ~(disable << 8)) | (enable << 8);
}
void pc_animate_start(PcFieldSequence *p, BoardSound sound) {
    struct Mtx22 m;
    int t;
    ++p->step;
    MTX_SetScale22_(&m, 4096, 4096);
    if (p->step == 13)
        sound(136, -1, 0, 1);
    t = p->step;
    if (t <= 1) {
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m, 128, 28, 0, 192);
    } else if (t < 16) {
        int a = (unsigned short)((t << 16) / 16) >> 4;
        int scale;
        MTX_Rot22_(&m, pc_sine(a), pc_cosine(a));
        scale = 65536 / (32 - t);
        MTX_ScaleApply22(m.m, m.m, scale, scale);
        G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg2Transform, &m, 128, 28, 0, -68);
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m, 128, 28, 0, -68);
        planes(0, 4, 0);
        planes(1, 8, 0);
    } else if (t < 40) {
        int b;
        G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg2Transform, &m, 128, 28, 0, -68);
        G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg3Transform, &m, 128, 28, 0, -192);
        planes(0, 4, 0);
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m, 128, 28, 0, -192);
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m, 128, 28, 0, -68);
        planes(1, 8, 0);
        b = (t - 16) / 2 - 16;
        G2x_SetPlaneBrightness(&H(0x0050), 51, b);
        G2x_SetPlaneBrightness(&H(0x1050), 51, b);
    } else if (t <= 56) {
        int a = (t - 40) * 2;
        int b = 32 - a;
        int y3 = (a * 96 + b * 324) / 32;
        int y1 = (a * 40 + b * -188) / 32;
        int y0 = (a * 40 + b * 68) / 32;
        int y2 = (a * 96 + b * 68) / 32;
        G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg2Transform, &m, 128, 28, 0, -y0);
        if (y1 + 256 < 192) {
            H(0x000e) = (H(0x000e) & 0x43) | 0x4700;
            G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg3Transform, &m, 128, 28, 0, -(y1 + 256));
        } else if (y3 < 192) {
            H(0x000e) = (H(0x000e) & 0x43) | 0x4f04;
            G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg3Transform, &m, 128, 28, 0, -y3);
        } else {
            G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg3Transform, &m, 128, 28, 0, -192);
        }
        if (y3 - 256 >= -56) {
            H(0x100c) = (H(0x100c) & 0x43) | 0x5f18;
            G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m, 128, 28, 0, -(y3 - 256));
        } else if (y1 >= -56) {
            H(0x100c) = (H(0x100c) & 0x43) | 0x5e10;
            G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m, 128, 28, 0, -y1);
        } else {
            G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m, 128, 28, 0, -192);
        }
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m, 128, 28, 0, -y2);
        planes(0, 12, 0);
        planes(1, 12, 0);
        H(0x0050) = 0;
        H(0x1050) = 0;
    } else if (t < 88) {
        int b = 16 - (t - 56);
        if (b < 0)
            return;
        G2x_SetPlaneBrightness(&H(0x0050), 12, b);
        G2x_SetPlaneBrightness(&H(0x1050), 12, b);
    } else if (t < 104) {
        int a = t - 88;
        int b = 16 - a;
        G2x_SetBlendAlpha_(&H(0x0050), 12, 63, b, a);
        G2x_SetBlendAlpha_(&H(0x1050), 12, 63, b, a);
    } else {
        planes(0, 0, 12);
        planes(1, 0, 12);
        H(0x0050) = 0;
        H(0x1050) = 0;
        p->state = 0;
        Ov002_EnableDuelStatus(&gOv002_DuelStatus, 1);
    }
}
void pc_animate_result(PcFieldSequence *p, BoardSound sound) {
    const char *file;
    int height = 0;
    int sub = 0;
    struct Mtx22 m;
    GraphicsLoadRequest o;
    int n, remaining, half, y, scale;
    unsigned int planes;
    file = 0;
    switch (p->state) {
    case 6:
        file = gOv002_SurrenderNoticePath;
        height = 48;
        break;
    case 7:
        file = gOv002_TimeNotice0Path;
        height = 40;
        break;
    case 8:
        file = gOv002_ExtraNoticePath;
        sub = 1;
        height = 40;
        break;
    case 9:
        file = gOv002_SuddenNoticePath;
        sub = 1;
        height = 40;
        break;
    }
    switch (p->step) {
    case 0:
        if (++p->timer < 4)
            return;
        p->step++;
        p->timer = 0;
        break;
    case 1:
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForBG(0x60);
        GX_SetGraphicsMode(1, 5, 1);
        H(0x000c) &= ~3;
        H(0x000c) = (H(0x000c) & 0x43) | 0x4700;
        MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
        MIi_CpuClearFast(0, G2_GetBG2CharPtr(), 0x40);
        if (sub) {
            GXS_SetGraphicsMode(5);
            H(0x100c) &= ~3;
            H(0x100c) = (H(0x100c) & 0x43) | 0x5e10;
            MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
            MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), 0x40);
        }
        GraphicsLoad_Init(&o);
        o.file = File_Load(file, 4, 0);
        o.layer = 2;
        o.map = 0;
        o.tileOffset = 0x40;
        o.useExtendedPalette = 0;
        o.paletteOffset = 0;
        GraphicsLoad_Run(&o);
        if (sub) {
            o.layer = 7;
            o.useExtendedPalette = 1;
            o.extendedSlot = 7;
            o.paletteOffset = 0x200;
            GraphicsLoad_Run(&o);
        }
        Memory_Free(o.file);
        MTX_SetScale22_(&m, 0xc00, 0xc00);
        half = height / 2;
        y = -(0x60 - half);
        G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg2Transform, &m, 0x80, half, 0, y);
        H(0x0050) = 0;
        if (sub) {
            G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m, 0x80, half, 0, y);
            H(0x1050) = 0;
        }
        p->step++;
        p->timer = 0;
        switch (p->state) {
        case 7:
            sound(0x8b, -1, 0, 1);
            break;
        case 6:
            sound(0x8d, -1, 0, 1);
            break;
        case 8:
        case 9:
            sound(0x8c, -1, 0, 1);
            break;
        }
        break;
    case 2:
        n = p->timer + 1;
        remaining = 16 - n;
        scale = 0x1000 - (remaining << 11) / 16;
        p->timer = n;
        MTX_SetScale22_(&m, scale, scale);
        half = height / 2;
        y = -(0x60 - half);
        G2x_SetBGyAffine_((uintptr_t)gOv002_MainBg2Transform, &m, 0x80, half, 0, y);
        G2x_SetBlendAlpha_(&H(0x0050), 4, 0x3f, n, remaining);
        planes = (W(0x0000) & 0x1f00) >> 8;
        W(0x0000) = (W(0x0000) & ~0x1f00) | ((planes | 4) << 8);
        if (sub) {
            G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m, 0x80, half, 0, y);
            G2x_SetBlendAlpha_(&H(0x1050), 4, 0x3f, n, remaining);
            planes = (W(0x1000) & 0x1f00) >> 8;
            W(0x1000) = (W(0x1000) & ~0x1f00) | ((planes | 4) << 8);
        }
        if (p->timer < 16)
            return;
        p->step++;
        p->timer = 0;
        break;
    case 3:
        if (++p->timer < 100)
            return;
        p->step++;
        p->timer = 0;
        break;
    case 4:
        p->timer++;
        n = 16 - p->timer;
        remaining = 16 - n;
        G2x_SetBlendAlpha_(&H(0x0050), 4, 0x3f, n, remaining);
        if (sub)
            G2x_SetBlendAlpha_(&H(0x1050), 4, 0x3f, n, remaining);
        if (p->timer < 16)
            return;
        p->step++;
        p->timer = 0;
        break;
    case 5:
        planes = (W(0x0000) & 0x1f00) >> 8;
        W(0x0000) = (W(0x0000) & ~0x1f00) | ((planes & ~4) << 8);
        H(0x0050) = 0;
        if (sub) {
            planes = (W(0x1000) & 0x1f00) >> 8;
            W(0x1000) = (W(0x1000) & ~0x1f00) | ((planes & ~4) << 8);
            H(0x1050) = 0;
        }
        Ov002_SetDuelStatusVisible(&gOv002_DuelStatus, 1);
        p->state = 0;
        break;
    }
}
void pc_update_field(PcFieldSequence *p, BoardSound sound) {
    switch (p->state) {
    case 4:
        Ov002_UpdateNextTurnBanner(p);
        break;
    case 3:
        Ov002_UpdatePhaseBanner(p);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        pc_animate_result(p, sound);
        break;
    case 5:
    case 10:
        p->step++;
        break;
    }
}

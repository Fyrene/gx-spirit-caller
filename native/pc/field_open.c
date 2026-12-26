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
extern char data_ov002_022cbe74[], data_ov002_022cbe8c[], data_ov002_022cbea4[], data_ov002_022cbebc[];
extern char data_ov002_022cbed8[], data_ov002_022cbef8[], data_ov002_022cbf18[], data_ov002_022cbf34[];
extern unsigned char data_ov002_022d0fb4[], data_ov002_022d0fc4[], data_ov002_022d0fd4[],
    data_ov002_022d0fe4[];
int func_0208cf58(void), func_0208cf44(void), func_0201174c(void);
void func_0208e2f4(volatile u16 *, int, int);
void MTX_ScaleApply22(int *, int *, int, int);
#define H(offset) (*(volatile u16 *)(host_io + (offset)))
#define W(offset) (*(volatile u32 *)(host_io + (offset)))

static void load_field_image(void *file, int layer, int palette) {
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = file;
    b.layer = layer;
    b.paletteOffset = palette;
    if (layer >= 5) {
        b.useExtendedPalette = 1;
        b.extendedSlot = 7;
    }
    GraphicsLoad_Run(&b);
}
static void func_ov002_022a392c(PcFieldSequence *p, CloseBoardEffect close_effect) {
    char buf[96];

    struct Mtx22 m;
    void *t1, *t2;
    if (gSharedState.duelType == 2) {
        t1 = File_Load(data_ov002_022cbe74, 4, 0);
        t2 = File_Load(data_ov002_022cbe8c, 4, 0);
    } else if (gSharedState.duelType == 1) {
        t1 = File_Load(data_ov002_022cbea4, 4, 0);
        int index;
        memcpy(&index, gSharedState.padb90, sizeof index);
        if ((unsigned)snprintf(buf, sizeof buf, data_ov002_022cbebc, index + 1) >= sizeof buf)
            abort();
        t2 = File_Load(buf, 4, 0);
    } else {
        pc_open_round(p, 2, 0, close_effect);
        return;
    }
    func_0208cf58();
    func_0208cf44();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 5, 1);
    H(0x000c) = (H(0x000c) & ~3) | 1;
    H(0x000c) = (H(0x000c) & 0x43) | 0x4700;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    H(0x000e) &= ~3;
    H(0x000e) = (H(0x000e) & 0x43) | 0x4f04;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    load_field_image(t1, 2, 0);
    load_field_image(t2, 3, -1);
    Task_Invoke(t1);
    Task_Invoke(t2);
    *(u16 *)host_palette = 0;
    {
        u32 display = W(0x0000) & ~0x1f00;
        W(0x0000) = display;
    }
    func_0208b0f0(&m, 0x800, 0x800);
    G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fb4, &m, 128, 20, 0, -56);
    G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fc4, &m, 128, 20, 0, -96);
}
static void func_ov002_022a3f44(CloseBoardEffect close_effect) {

    void *a, *b;

    if (func_0201174c()) {
        a = File_Load(data_ov002_022cbed8, 4, 0);
        b = File_Load(data_ov002_022cbef8, 4, 0);
    } else {
        a = File_Load(data_ov002_022cbf18, 4, 0);
        b = File_Load(data_ov002_022cbf34, 4, 0);
    }
    func_0208e2f4(&H(0x0050), 0x33, -16);
    func_0208e2f4(&H(0x1050), 0x33, -16);
    {
        u32 bits = (W(0x0000) & 0x1f00) >> 8;
        W(0x0000) = (W(0x0000) & ~0x1f00) | ((bits | 1) << 8);
    }
    func_0208cf58();
    func_0208cf44();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 5, 1);
    H(0x000c) &= ~3;
    H(0x000c) = (H(0x000c) & 0x43) | 0x4700;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    H(0x000e) &= ~3;
    H(0x000e) = (H(0x000e) & 0x43) | 0x4f04;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    load_field_image(a, 2, 0);
    load_field_image(b, 3, -1);
    GXS_SetGraphicsMode(5);
    H(0x100c) &= ~3;
    H(0x100c) = (H(0x100c) & 0x43) | 0x5e10;
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
    H(0x100e) &= ~3;
    H(0x100e) = (H(0x100e) & 0x43) | 0x5f18;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    load_field_image(a, 7, 512);
    load_field_image(b, 8, 512);
    Task_Invoke(a);
    Task_Invoke(b);
    pc_board_request(&data_ov002_022d1b7c, 0x1a, 0, close_effect);
}
void func_ov002_022a3b84(PcFieldSequence *p, BoardSound sound, CloseBoardEffect close_effect) {
    struct Mtx22 m;
    int t, left, scale;
    switch (p->step) {
    case 0:
        if (p->timer == 0)
            sound(0x8a, -1, 0, 1);
        {
            int index;
            t = p->timer;
            left = 16 - t;
            p->timer++;
            scale = 0x1000 - left * 3072 / 16;
            index = ((u16)((t << 16) / 8) >> 4) * 2;
            MTX_Rot22_(&m, pc_sine(index / 2), pc_cosine(index / 2));
        }
        MTX_ScaleApply22(m.m, m.m, scale, scale);
        G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fb4, &m, 128, 20, 0, -56);
        G2x_SetBlendAlpha_(&H(0x0050), 4, 63, t, left);
        {
            u32 bits = (W(0x0000) & 0x1f00) >> 8;
            W(0x0000) = (W(0x0000) & ~0x1f00) | ((bits | 4) << 8);
        }
        if (p->timer > 16) {
            p->step++;
            p->timer = 0;
        }
        break;
    case 1:
        t = p->timer++;
        func_0208e2f4(&H(0x0050), 4, 16 - (t % 8) * 2);
        if (p->timer >= 16) {
            p->step++;
            p->timer = 0;
        }
        break;
    case 2:
        t = ++p->timer;
        left = 16 - t;
        scale = 0x1000 - left * 3072 / 16;
        func_0208b0f0(&m, scale, scale);
        G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fc4, &m, 128, 20, 0, -96);
        G2x_SetBlendAlpha_(&H(0x0050), 8, 63, t, left);
        {
            u32 bits = (W(0x0000) & 0x1f00) >> 8;
            W(0x0000) = (W(0x0000) & ~0x1f00) | ((bits | 8) << 8);
        }
        if (p->timer >= 16) {
            p->step++;
            p->timer = 0;
        }
        break;
    case 3:
        t = p->timer++;
        func_0208e2f4(&H(0x0050), 8, 16 - (t % 8) * 2);
        if (p->timer >= 16) {
            p->step++;
            p->timer = 0;
        }
        break;
    case 4:
        if (++p->timer >= 32) {
            p->step++;
            p->timer = 0;
        }
        break;
    case 5:
        t = ++p->timer;
        scale = (t << 8) / 16;
        func_0208b0f0(&m, 0x1000, 0x1000);
        G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fb4, &m, 128, 20, scale, -56);
        G2x_SetBGyAffine_((uintptr_t)data_ov002_022d0fc4, &m, 128, 20, -scale, -96);
        if (p->timer >= 16) {
            p->step++;
            p->timer = 0;
        }
        break;
    case 6:
        pc_open_round(p, 2, 0, close_effect);
        break;
    }
}

/* Opening branches of 022a57b8, including the recursive handoff from
 * the round title to the duel intro. */
void pc_open_round(PcFieldSequence *state, int mode, int index, CloseBoardEffect close_effect) {
    *state = (PcFieldSequence){.state = mode, .index = index};
    switch (mode) {
    case 1:
        func_ov002_022a392c(state, close_effect);
        break;
    case 2:
        func_ov002_022a3f44(close_effect);
        break;
    default:
        abort();
    }
}

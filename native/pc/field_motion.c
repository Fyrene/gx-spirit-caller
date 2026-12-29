/* Complete EUR banner animations, 022a4a30 and 022a4ed8. */
#include "field_draw.h"
#include "field_menu.h"
#include "game/scene2d.h"
#include "nitro/fx_mtx.h"
#include <string.h>

extern unsigned char host_io[8192];
extern unsigned char gOv002_SubBg2Transform[], gOv002_SubBg3Transform[];
extern PcFieldMenu gOv002_BoardView;
void G2x_SetPlaneBrightness(volatile u16 *, int, int);
#define SUB_DISPLAY (*(volatile u32 *)(host_io + 0x1000))
#define SUB_BG3 (*(volatile u16 *)(host_io + 0x100e))
#define SUB_BLEND (*(volatile u16 *)(host_io + 0x1050))

unsigned pc_field_layout(void) {
    u32 options;
    memcpy(&options, (const unsigned char *)&gSave + sizeof gSave.playTime, sizeof options);
    return (options >> 3) & 3;
}

/* The entire EUR function is BX LR. Verified in check_frame_bindings.py. */
void Ov002_PhaseDisplayStub(PcFieldMenu *menu, int index) {
    (void)menu;
    (void)index;
}
void Ov002_UpdatePhaseBanner(PcFieldSequence *p) {
    struct Mtx22 m;
    int mode, x, y;
    mode = pc_field_layout();
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    if (p->step < 16) {
        int left, scale;
        u32 bits = (SUB_DISPLAY & 0x1f00) >> 8;
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits | 8) << 8);
        left = 16 - ++p->step;
        scale = 0x1000 - (left << 10) / 8;
        G2x_SetBlendAlpha_(&SUB_BLEND, 8, 63, p->step, left);
        MTX_SetScale22_(&m, scale, scale);
        G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m, 128, 16, -x, -y);
        p->timer = 0;
    } else if (p->step == 16) {
        if (p->timer == 0) {
            MTX_SetScale22_(&m, 0x1000, 0x1000);
            G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m, 128, 16, -x, -y);
            SUB_BG3 &= ~3;
        }
        ++p->timer;
        if (p->index != 3) {
            p->step += p->timer >= 16;
            SUB_BLEND = 0;
        } else {
            p->step += p->timer >= 32;
            if (p->timer <= 16)
                G2x_SetPlaneBrightness(&SUB_BLEND, 8, 16 - p->timer);
        }
    } else if (p->step < 24) {
        int left;
        left = (24 - ++p->step) * 2;
        G2x_SetBlendAlpha_(&SUB_BLEND, 8, 63, left, 16 - left);
    } else {
        u32 bits = (SUB_DISPLAY & 0x1f00) >> 8;
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits & ~8) << 8);
        SUB_BLEND = 0;
        Ov002_PhaseDisplayStub(&gOv002_BoardView, p->index);
        p->state = 0;
    }
}
void Ov002_UpdateNextTurnBanner(PcFieldSequence *p) {
    struct Mtx22 m1, m2;
    int mode, x, y;
    u32 bits;
    mode = pc_field_layout();
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    ++p->step;
    bits = ((SUB_DISPLAY & 0x1f00) >> 8) & ~12;
    if (p->step < 8) {
        int scale = ((8 - p->step) << 12) / 8;
        MTX_SetScale22_(&m1, 0x1000, 0x1000);
        MTX_SetScale22_(&m2, 0x1000 + scale, 0x1000 + scale);
        G2x_SetBlendAlpha_(&SUB_BLEND, 8, 63, p->step * 2, 16 - p->step * 2);
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits | 8) << 8);
    } else if (p->step < 16) {
        MTX_SetScale22_(&m1, 0x1000, 0x1000);
        MTX_SetScale22_(&m2, 0x1000, 0x1000);
        SUB_BLEND = 0;
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits | 8) << 8);
    } else if (p->step < 32) {
        int elapsed;
        MTX_SetScale22_(&m1, 0x1000, 0x1000);
        MTX_SetScale22_(&m2, 0x1000, 0x1000);
        elapsed = p->step - 16;
        G2x_SetBlendAlpha_(&SUB_BLEND, 4, 63, elapsed, 16 - elapsed);
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits | 12) << 8);
    } else if (p->step < 40) {
        MTX_SetScale22_(&m1, 0x1000, 0x1000);
        MTX_SetScale22_(&m2, 0x1000, 0x1000);
        SUB_BLEND = 0;
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits | 4) << 8);
    } else if (p->step < 48) {
        int scale = ((p->step - 40) << 12) / 8;
        int left;
        MTX_SetScale22_(&m1, 0x1000 + scale, 0x1000 + scale);
        MTX_SetScale22_(&m2, 0x1000, 0x1000);
        left = 16 - (p->step - 40) * 2;
        G2x_SetBlendAlpha_(&SUB_BLEND, 4, 63, left, 16 - left);
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | ((bits | 4) << 8);
    } else {
        MTX_SetScale22_(&m1, 0x1000, 0x1000);
        MTX_SetScale22_(&m2, 0x1000, 0x1000);
        SUB_DISPLAY = (SUB_DISPLAY & ~0x1f00) | (bits << 8);
        p->state = 0;
    }
    G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg2Transform, &m1, 128, 16, -x, -y);
    G2x_SetBGyAffine_((uintptr_t)gOv002_SubBg3Transform, &m2, 128, 16, -x, -y);
}

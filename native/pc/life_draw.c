/* EUR 022b3fbc, 022b4588 and 022b4df0. Coordinates wrap at the
 * hardware sprite boundary. Keep the original random calls in draw order. */
#include "life_hud.h"
#include "rotation.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include <nitro/g2.h>
#include <nitro/fx_mtx.h>
#include <nnsys/g2d.h>
#include <string.h>
extern int gOv002_DuelInfo[];
extern u8 gOv002_DuelSpriteOamManager[], host_io[], host_palette[];
extern int rand(void);
extern void G2x_SetPlaneBrightness(volatile u16 *, int, int);
typedef struct {
    u32 attr;
    u16 tile, pad;
} HudObject;

static void emit(u32 attrs, int x, int y, int tile) {
    HudObject obj = {(attrs & 0xfe00ff00u) | ((x & 511) << 16) | (y & 255), tile, 0};
    NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &obj, 1);
}

void Ov002_DrawLifePointChange(PcLifeHud *hud, int side) {
    int phase = hud->scale, mode = hud->mode, value = hud->change[side];
    if (!phase || mode == 5 || !value)
        return;
    int x = side == (gOv002_DuelInfo[1] ^ 1) ? 192 : 64;
    int y = mode == 4 ? 80 : 48;
    int scale = 0, wave = 0, offset = 0;
    if (phase > 128) {
        offset = (phase - 128) / 8;
        switch (mode) {
        case 0:
            y += offset / 2;
            break;
        case 1:
            scale = 1;
            break;
        case 2:
        case 4:
            x += rand() % 3 - 1;
            offset = 0;
            wave = 1;
            break;
        case 3:
            y -= offset / 2;
            break;
        }
    } else if (phase < 128) {
        offset = (128 - phase) / 8;
        if (!mode)
            y -= offset / 2;
        else if (mode >= 1 && mode <= 4)
            y += offset / 2;
    }
    G2x_SetBlendAlpha_(host_io + 0x50, 0, 63, 16 - offset, offset);
    unsigned magnitude = value < 0 ? 0u - (u32)value : (u32)value;
    int digits[11], n = 0;
    do {
        digits[n++] = magnitude % 10;
        magnitude /= 10;
    } while (magnitude);
    digits[n++] = 10 + (value > 0);
    x += n * 8;
    for (int i = 0; i < n; i++) {
        int t = phase - 192 + i * 12;
        x -= 16;
        if (t < 0)
            t = 0;
        if ((scale || wave) && t > 64)
            continue;
        int tile = (0x4780 + digits[i] * 512) / 32;
        if (scale) {
            struct Mtx22 matrix;
            int s = 4096 - t * 4096 / 128;
            MTX_SetScale22_(&matrix, s, s);
            u32 index = NNS_G2dEntryOamManagerAffine(gOv002_DuelSpriteOamManager, &matrix);
            emit(0x8000a700u | (index << 25), x - 8, y - 16, tile);
        } else {
            int dy = wave ? ((pc_sine(t * 32) * 16) >> 12) : 0;
            emit(0x8000a400u, x, y - dy, tile);
        }
    }
}

void Ov002_DrawPortraitsAndTurn(PcLifeHud *hud) {
    int player = gOv002_DuelInfo[1];
    int slide = (4 - hud->progress) * 16;
    for (int i = 0; i < 2; i++) {
        int other = i == (player ^ 1);
        int x = other ? slide + 207 : 1 - slide;
        if (!other && (gSharedState.duelType == 1 || gSharedState.duelType == 2))
            emit(0x40002000, x, 1, 0x19c);
        if (hud->scale > 128 && hud->change[i] && (hud->mode == 1 || hud->mode == 2))
            x += rand() % 5 - 2;
        emit(0xc0002000, x, 1, 0x400 | (other ? 0xa0 : 0x20));
    }
    if (hud->first < 0)
        return;
    int progress = hud->slide[0];
    int distance = progress - 128;
    if (distance < 0)
        distance = -distance;
    int pos = slide + 64 - distance / 2;
    if ((progress > 128) ^ (hud->first == (player ^ 1)))
        pos += 206;
    else
        pos = -pos;
    unsigned turn = gOv002_Duel.turnCount + 1;
    if (turn >= 99)
        turn = 99;
    for (int cursor = pos + 25; turn; turn /= 10, cursor -= 7)
        emit(0x2000, cursor, 42, 0x400 | ((0x2400 + turn % 10 * 64) / 32));
    /* 022b4588 keeps the digit's priority when changing palette and
     * clearing only the low ten tile bits. The border follows the portrait. */
    emit(0xc0004000, pos, 18, 0xf400);
    emit(0xc0004000, pos, 0, 0xf400);
    u32 pair = ((progress > 128) ^ (hud->first == player)) ? 0x7a6e69c9 : 0x459e3519;
    memcpy(host_palette + 0x3fc, &pair, 4);
}

#define H(offset) (*(volatile u16 *)(host_io + (offset)))
void Ov002_DrawResultBanner(PcLifeHud *hud) {
    int tick = hud->countdown;
    if (!hud->enabled || !tick)
        return;
    int offset = 0;
    if (tick < 32) {
        offset = (32 - tick) * 124 / 32;
        H(0x40) = 511;
        H(0x44) = 0x447c;
    } else if (hud->visible) {
        volatile u32 *display = (volatile u32 *)host_io;
        if (tick < 48) {
            H(0x48) |= 63;
            H(0x4a) = (H(0x4a) & ~63) | 31;
            *display = (*display & ~0xe000u) | 0x2000;
            H(0x40) = 511;
            H(0x44) = 0x447c;
            G2x_SetPlaneBrightness(&H(0x50), 16, ((48 - tick) * 2) % 16);
        } else {
            int a = tick < 64 ? (tick - 48) * 2 : 32;
            H(0x40) = 511;
            H(0x44) = ((96 - a) << 8) | (96 + a);
            G2x_SetPlaneBrightness(&H(0x50), 1, -12);
            *display = (*display & ~0xe000u) | 0x2000;
        }
    }
    for (int row = 0; row < 12; row++)
        for (int col = 0; col < 2; col++)
            emit(0x8000a000, 32 + 16 * row, 68 + 24 * col + ((row & 1) ? offset : -offset),
                 (0x4780 + row * 0x380 + col * 0x180) / 32);
    hud->countdown += 2;
}

/* EUR 022a96a8 and 022a9d9c. Board mark storage is shared with 022a7e00. */
#include "field_menu.h"
#include "rotation.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include <nitro/g2.h>
#include <nitro/fx_mtx.h>
#include <nnsys/g2d.h>
#include <string.h>
typedef struct {
    int x, y;
} Vec;
typedef struct {
    u16 side : 1, index : 5, offset : 8, active : 1, pad : 1;
} Bits;
typedef struct {
    u32 attr;
    u16 tile;
    u16 pad;
} CursorSprite;
extern char gOv002_BoardOamManager[];
extern u8 host_io[], host_palette[];
extern void *Ov002_GetListCard(int i);
extern u32 Ov002_FindCard(u32);
extern int Ov002_ScrollHandToCard(void *self, int index);
extern int Ov002_IsHandIndexInView(void *self, int index);
extern void Ov002_GetBoardPosition(Vec *out, char *self, int side, int index, int offset);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
static int copy_key(int index) {
    Ov002CardWord *c = Ov002_GetListCard(index);
    return c->index * 2 + c->player;
}
void Ov002_DrawMaterialMarks(void *board) {
    PcFieldMenu *self = board;
    PcFieldMarks *marks = &self->marks;
    struct Mtx22 temp, matrix, scaled;
    int seen, i;
    CursorSprite sprite = {0};
    Vec hpos, pos, hp, p;
    Bits high, b;
    int id, packed, n, angle, scale;
    if (marks->count == 0 && marks->timer == 0)
        return;
    sprite.attr = 0x80002100;
    sprite.tile = 0x155d;
    if (marks->timer != 0) {
        n = marks->selected;
        if (n >= 0) {
            id = copy_key(n - 1);
        } else
            id = marks->entries[marks->count];
        packed = Ov002_FindCard(id);
        high.side = (u8)packed;
        high.index = (u8)((u16)packed >> 8);
        high.offset = (u16)((u32)packed >> 16);
        if (high.index == 11)
            Ov002_ScrollHandToCard(&self->hands[high.side], high.offset);
        Ov002_GetBoardPosition(&hp, board, high.side, high.index, high.offset);
        hpos = hp;
        n = marks->timer;
        scale = n < 16 ? n : 16;
        angle = (u16)(-(self->angle + (32 - n)) << 8) >> 4;
        MTX_Rot22_(&temp, pc_sine(angle), pc_cosine(angle));
        n = (marks->timer << 10) / 32 + 0xc00;
        MTX_ScaleApply22(temp.m, scaled.m, n, n);
        sprite.attr =
            (sprite.attr & 0xfe00ff00) | ((hpos.y - 32) & 255) | (((hpos.x - 32) & 511) << 16);
        sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
        sprite.attr = (sprite.attr & ~0xc00) | 0x400;
        n = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, &scaled);
        sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 | ((u32)n << 25);
        G2x_SetBlendAlpha_(host_io + 0x1050, 0, 63, scale, 16 - scale);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
    }
    angle = (u16)(-self->angle << 8) >> 4;
    MTX_Rot22_(&matrix, pc_sine(angle), pc_cosine(angle));
    n = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, &matrix);
    sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 | ((u32)n << 25);
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
    seen = 0;
    for (i = 0; i < marks->active; i++) {
        if (marks->selected >= 0) {
            if (((Ov002CardWord *)Ov002_GetListCard(i))->marked)
                continue;
            {
                id = copy_key(i);
            }
        } else
            id = marks->entries[i];
        packed = Ov002_FindCard(id);
        b.side = (u8)packed;
        b.index = (u8)((u16)packed >> 8);
        b.offset = (u16)((u32)packed >> 16);
        if (b.index == 14) {
            if (seen != 0)
                continue;
            seen = 1;
        }
        if (b.index == 11 && Ov002_IsHandIndexInView(&self->hands[b.side], b.offset) == 0)
            continue;
        Ov002_GetBoardPosition(&p, board, b.side, b.index, b.offset);
        pos = p;
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos.y - 16) & 255) | (((pos.x - 16) & 511) << 16);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
    }
}

extern unsigned short gOv002_ActionMenu[];
extern int gOv002_DuelInfo[];
extern struct {
    char pad[0xd0];
    int mode;
} gOv002_DuelScene;
extern int Ov002_IsKind1SelectionActive(unsigned short *);
extern unsigned int Touch_IsHeld(void);
extern int Ov002_CanTouchBoard(char *);
struct Obj;
extern int Ov002_IsCursorOnOpponentCard(struct Obj *);
extern int Ov002_GetBoardCursorAlpha(char *);
void Ov002_DrawBoardCursor(void *board) {
    PcFieldMenu *m = board;
    char *self = board;
    Bits cursorBits, pressed;
    memcpy(&cursorBits, &m->cursor, sizeof cursorBits);
    memcpy(&pressed, &m->pressed, sizeof pressed);
    int colors[6];
    CursorSprite sprite = {0};
    Vec pos3, pos2, pos;
    CursorSprite cursor = {0};
    Vec cp;
    Vec s, r, q, p;
    int a, b, i, j, sel, tile, n, alpha;
    if (gOv002_ActionMenu[0] != 0) {
        sprite.attr = 0x80000000;
        sprite.tile = 0x3573;
        if (Ov002_IsKind1SelectionActive(gOv002_ActionMenu) != 0) {
            Ov002_GetBoardPosition(&s, self, gOv002_DuelInfo[1], 13, 0);
            pos3 = s;
            n = gSharedState.frame;
            sprite.tile &= ~0xc00;
            sprite.attr = (sprite.attr & 0xfe00ff00) |
                          ((pos3.y - 32 + ((pc_sine((u32)n << 7) * 4) >> 12)) & 255) |
                          (((pos3.x - 16) & 511) << 16);

            sprite.attr |= 0x2000;
            sprite.attr &= ~0xc00;
            sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
            n = ((n / 16) & 1) * 0x400 + 0xb980;
            sprite.tile = (sprite.tile & ~0x3ff) | (n / 128);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        } else {
            a = (((m->angle) >> 1) & 3) * 0x200;
            b = ((m->angle) & 3) * 0x200;
            for (i = 0; i < 2; i++) {
                if (i == pressed.side && Touch_IsHeld() != 0 && Ov002_CanTouchBoard(self) != 0)
                    sel = pressed.index;
                else
                    sel = -1;
                for (j = 0; j < 15; j++) {
                    if ((m->mask[i] & (1 << j)) && j != 11) {
                        tile = sel == j ? b : a;
                        Ov002_GetBoardPosition(&r, self, i, j, 0);
                        pos2 = r;
                        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos2.y - 16) & 255) |
                                      (((pos2.x - 16) & 511) << 16);
                        n = tile + 0xb980 + ((j < 10) << 11);
                        sprite.tile = (sprite.tile & ~0x3ff) | (n / 128);
                        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                    }
                }
                if (i == pressed.side && pressed.index == 11 && Touch_IsHeld() != 0 &&
                    Ov002_CanTouchBoard(self) != 0)
                    sel = pressed.offset;
                else
                    sel = -1;
                n = m->hands[i].count;
                if (n >= 8)
                    n = 8;
                for (j = n - 1; j >= 0; j--) {
                    int offset = j + m->hands[i].base;
                    if (m->mask[i] & (1 << (j + 16))) {
                        tile = sel == offset ? b : a;
                        Ov002_GetBoardPosition(&q, self, i, 11, offset);
                        pos = q;
                        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos.y - 16) & 255) |
                                      (((pos.x - 16) & 511) << 16);
                        n = tile + 0xb980;
                        sprite.tile = (sprite.tile & ~0x3ff) | (n / 128);
                        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                    }
                }
            }
        }
    }
    if (!cursorBits.active)
        return;
    if ((m->timer & 4) || m->missed != 0)
        return;
    Ov002_GetBoardPosition(&p, self, cursorBits.side, cursorBits.index, cursorBits.offset);
    cp = p;
    cursor.attr = (((cp.x - 16) & 511) << 16) | (((cp.y - 16) & 255) | 0x80000000);
    cursor.tile = 0x400;
    if (cursorBits.index <= 9)
        cursor.tile = (cursor.tile & ~0x3ff) | 4;
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &cursor, 1);
    if (Ov002_IsCursorOnOpponentCard((struct Obj *)self) != 0) {
        colors[0] = 31;
        colors[1] = 24;
        colors[2] = 28;
        colors[3] = 31;
        colors[4] = 3;
        colors[5] = 18;
    } else {
        colors[0] = 0;
        colors[1] = 31;
        colors[2] = 30;
        colors[3] = 0;
        colors[4] = 14;
        colors[5] = 31;
    }
    alpha = 0;
    if (gOv002_DuelScene.mode == 0)
        alpha = Ov002_GetBoardCursorAlpha(self);
    n = 256 - alpha;
    for (alpha = 0; alpha < 6; alpha++)
        colors[alpha] = 31 + (((colors[alpha] - 31) * n) >> 8);
    u16 hi = colors[0] | (colors[1] << 5) | (colors[2] << 10);
    u16 lo = colors[3] | (colors[4] << 5) | (colors[5] << 10);
    memcpy(host_palette + 0x61e, &hi, 2);
    memcpy(host_palette + 0x61c, &lo, 2);
}

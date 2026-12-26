/* EUR 022a9144. Both point and rotation outputs are host pointers. */
#include "field_menu.h"
#include "game/ov002_duel.h"
#include "rotation.h"
#include <nitro/fx_mtx.h>
#include <nnsys/g2d.h>

typedef struct {
    int x, y;
} Point;
typedef struct {
    u32 packed;
    u16 tag, pad;
} Event;
extern int data_ov002_022cd73c[];
extern char data_ov002_022d0f98[];
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsHeld(void);
extern u16 FX_Atan2Idx(int, int);
extern int func_ov002_021be2d8(int, int, int);
extern int func_ov002_0229d2c8(void *);
extern void *func_ov002_022a6324(char *, int, int, int);
extern void func_ov002_022a6e04(Point *, char *, int, int, int);
extern int func_ov002_022a8694(char *);
static u32 place(u32 attr, int x, int y) {
    return (attr & 0xfe00ff00u) | ((y - 16) & 255) | (((u32)(x - 16) & 511) << 16);
}
void func_ov002_022a9144(void *board) {
    PcFieldMenu *m = board;
    char *self = board;
    int angle, x, y;
    struct Mtx22 mat;
    Event ev = {0};
    Point start, end, pos;
    if (!m->phase)
        return;
    ev.packed = 0x80002000;
    ev.tag = 0x1529;
    if (m->phase >= 3) {
        func_ov002_022a6e04(&start, self, m->player, m->slot, 0);
        if (m->phase == 3) {
            if (func_ov002_022a8694(self) && Touch_IsHeld())
                Touch_GetPoint(&end.x, &end.y);
            else
                func_ov002_022a6e04(&end, self, m->cursor & 1, (m->cursor >> 1) & 31,
                                    (m->cursor >> 6) & 255);
        } else
            func_ov002_022a6e04(&end, self, m->unk630, m->unk634 > 4 ? 7 : m->unk634, 0);
        y = start.y;
        angle = (u16)-FX_Atan2Idx(start.x - end.x, y - end.y);
        if (m->ticks < 128) {
            if (m->player == (data_ov002_022cd73c[1] ^ 1)) {
                angle -= 0x8000;
                angle *= m->ticks;
                angle /= 128;
                angle += 0x8000;
            } else {
                angle = (short)angle;
                angle *= m->ticks;
                angle /= 128;
            }
            angle = (u16)angle;
            x = start.x;
        } else {
            x = start.x + (m->ticks - 128) * (end.x - start.x) / 128;
            y = y + (m->ticks - 128) * (end.y - y) / 128;
        }
        MTX_Rot22_(&mat, pc_sine(angle >> 4), pc_cosine(angle >> 4));
        x -= (angle > 0 && angle <= 0x8000 ? 1 : 0);
        y -= (angle > 0x4000 && angle <= 0xc000 ? 1 : 0);
        ev.packed = place(ev.packed, x, y);
        {
            int affine = NNS_G2dEntryOamManagerAffine(data_ov002_022d0f98, &mat);
            ev.packed = (ev.packed & 0xc1fffcff) | 0x100 | ((u32)affine << 25);
            ev.tag = (ev.tag & ~0x3ff) | 0x131;
        }
        NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &ev, 1);
        if (m->ticks > 128) {
            start.x -= (angle > 0 && angle <= 0x8000 ? 1 : 0);
            start.y -= (angle > 0x4000 && angle <= 0xc000 ? 1 : 0);
            ev.packed = place(ev.packed, start.x, start.y);
            ev.tag = (ev.tag & ~0x3ff) | 0x139;
            NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &ev, 1);
        }
    }
    Ov002Player *player = &data_ov002_022cf16c.players[m->player & 1];
    if (m->second < 0) {
        m->second = 0;
        for (int i = 0; i < 5; i++) {
            if (player->slots[i].card.id) {
                if (func_ov002_021be2d8(m->player, i, 1))
                    m->second |= 1 << i;
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        if (m->phase > 2 && i == m->slot)
            continue;
        if (!player->slots[i].card.id)
            continue;
        if (func_ov002_0229d2c8(func_ov002_022a6324(self, m->player, i, 0)) != 0)
            continue;
        if (!(m->second & (1 << i)))
            continue;
        func_ov002_022a6e04(&pos, self, m->player, i, 0);
        ev.packed = place(ev.packed, pos.x, pos.y);
        ev.packed =
            (ev.packed & 0xc1fffcff) | (m->player == (data_ov002_022cd73c[1] ^ 1) ? 0x30000000 : 0);
        ev.tag = (ev.tag & ~0x3ff) | 0x129;
        NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &ev, 1);
    }
}

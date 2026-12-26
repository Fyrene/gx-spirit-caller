/* EUR 022a74e0. Share cursor and hands with the touch and sprite paths. */
#include "field_menu.h"
#include "menu/actions.h"
#include "controls.h"
#include "game/scene2d.h"
#include "sound.h"
#include <string.h>
typedef union {
    u16 raw;
    struct {
        u16 side : 1, kind : 5, idx : 8, flag : 1, pad : 1;
    };
} Bits;
typedef struct {
    int x, y;
} Point;
extern int data_ov002_022cd73c[], data_ov002_022d11bc[];
extern char data_ov002_022d0f2c[];
extern struct {
    int active;
    char pad[0x1c];
    int flag;
} data_ov002_022d1a48;
extern struct {
    char pad[0xec];
    u16 value;
} data_ov002_022d1910;
extern PcActions data_ov002_022d1a9c;
extern const signed char data_ov002_022ca480[], data_ov002_022ca490[], data_ov002_022ca4a0[],
    data_ov002_022ca4b0[];
extern void func_ov002_022a6e04(Point *, char *, int, int, int);
#include "field_draw.h"
/* EUR 022a6fec. Only the side and x coordinate affect the result. */
static int monster_column(int side, int x) {
    if (pc_field_layout() & 1)
        x += 24;
    int column = (x - 70) / 28;
    if (column <= 0)
        column = 0;
    if (column > 4)
        column = 4;
    return side == (data_ov002_022cd73c[1] ^ 1) ? 9 - column : column + 5;
}
extern int func_ov002_0229e010(void *, int),
    func_ov002_0229da1c(void *, int);
extern void func_ov002_022a82d4(char *, int), func_ov002_022aa7b8(void *);
extern int func_ov002_022a8454(char *), func_ov002_022aea30(void *, int), func_ov002_022ae718(u16 *),
    func_ov002_022a1870(int *);
extern void func_ov002_022aead0(void *), func_ov002_022aeb60(void *), func_ov002_022aebec(void *);
static void notify(void) {
    data_ov002_022d1a48.flag = 1;
    data_ov002_022d1910.value = 0xffff;
}
static void move(Bits *p, const signed char *theirs, const signed char *ours) {
    int n = p->side == (data_ov002_022cd73c[1] ^ 1) ? theirs[p->kind] : ours[p->kind];
    p->side ^= n < 0;
    p->kind = n < 0 ? -1 - n : n;
    p->idx = 0;
}
static int cursor_x(PcFieldMenu *board) {
    Point p;
    Bits pos = {.raw = board->cursor};
    func_ov002_022a6e04(&p, (char *)board, pos.side, pos.kind, pos.idx);
    return p.x;
}
static void vertical(PcFieldMenu *board, Bits *p, const signed char *theirs, const signed char *ours) {
    for (;;) {
        move(p, theirs, ours);
        if (p->kind == 11) {
            if (!board->hands[p->side].count) {
                board->cursor = p->raw;
                continue;
            }
            p->idx = func_ov002_0229e010(&board->hands[p->side], cursor_x(board));
        } else if (((board->cursor >> 1) & 31) == 11) {
            p->kind = monster_column(p->side, cursor_x(board));
        }
        return;
    }
}
void func_ov002_022a74e0(char *base) {
    PcFieldMenu *board = (void *)base;
    PcKeys keys = pc_read_keys();
    int busy, mode;
    memcpy(&busy, data_ov002_022d0f2c + 0xd4, 4);
    if (busy > 0)
        return;
    memcpy(&mode, data_ov002_022d0f2c + 0xc8, 4);

    Bits b = {.raw = board->cursor};
    int changed = 0;
    if (!(keys.current & 4)) {
        if (keys.repeat & 0x40)
            vertical(board, &b, data_ov002_022ca4b0, data_ov002_022ca4a0);
        if (keys.repeat & 0x80)
            vertical(board, &b, data_ov002_022ca4a0, data_ov002_022ca4b0);
        if (b.kind == 11) {
            int count = board->hands[b.side].count;
            if (count) {
                int index = b.idx;
                int step = b.side == (data_ov002_022cd73c[1] ^ 1) ? -1 : 1;
                if (keys.repeat & 0x20)
                    index -= step;
                if (keys.repeat & 0x10)
                    index += step;
                if (index < 0)
                    index = count - 1;
                if (index >= count)
                    index = 0;
                if (func_ov002_0229da1c(&board->hands[b.side], index))
                    func_ov002_022a82d4(base, 0);
                b.idx = index;
                b.flag = 1;
            } else {
                b.idx = 0;
                b.flag = 0;
            }
        } else {
            if (keys.repeat & 0x20)
                move(&b, data_ov002_022ca490, data_ov002_022ca480);
            if (keys.repeat & 0x10)
                move(&b, data_ov002_022ca480, data_ov002_022ca490);
            b.flag = 1;
        }
        if ((b.raw ^ board->cursor) & 0x3fff) {
            notify();
            Sound_PlayEffect(0x38, -1, 0, 3);
            changed = 1;
        }
    }
    if (b.kind == 11 && !board->hands[b.side].count) {
        b.kind = 7;
        b.idx = 0;
    }
    board->cursor = board->pressed = b.raw;
    PcActions *a = &data_ov002_022d1a9c;
    if (changed || !a->active)
        return;
    if (keys.previous & ~keys.current & 1) {
        if (func_ov002_022a8454(base))
            func_ov002_022aead0(a);
        else
            func_ov002_022aea30(a, 1);
    } else if (keys.pressed & 0x400)
        func_ov002_022aeb60(a);
    else if (keys.pressed & 2) {
        if (mode)
            func_ov002_022aeb60(a);
        else
            func_ov002_022aebec(a);
    } else if (keys.pressed & 0x300) {
        if (func_ov002_022ae718(&a->active)) {
            b.side = data_ov002_022cd73c[1];
            b.kind = 13;
            b.idx = 0;
            board->cursor = board->pressed = b.raw;
            notify();
            func_ov002_022aead0(a);
        } else if (!func_ov002_022a1870(data_ov002_022d11bc))
            func_ov002_022aeb60(a);
    }
    if (!(keys.current & 4) || !(keys.pressed & 0xf0))
        return;
    unsigned char *options = (unsigned char *)&gSave + sizeof gSave.playTime;
    if (keys.pressed & 0x30)
        *options ^= 8;
    if (keys.pressed & 0xc0)
        *options ^= 16;
    func_ov002_022aa7b8(board);
    data_ov002_022d1a48.active = 0;
}

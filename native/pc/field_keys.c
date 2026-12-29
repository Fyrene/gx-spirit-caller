#include "field_status.h"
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
extern int gOv002_DuelInfo[], gOv002_Dialog[];
extern char gOv002_DuelScene[];
extern struct {
    char pad[0xec];
    u16 value;
} data_ov002_022d1910;
extern PcActions gOv002_ActionMenu;
extern const signed char gOv002_CursorLeftAreas[], gOv002_BoardCursorMovesRight[], gOv002_AreaInFront[],
    gOv002_CursorDownAreas[];
extern void Ov002_GetBoardPosition(Point *, char *, int, int, int);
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
    return side == (gOv002_DuelInfo[1] ^ 1) ? 9 - column : column + 5;
}
extern int Ov002_GetHandIndexAtX(void *, int),
    Ov002_ScrollHandToCard(void *, int);
extern void Ov002_RefreshSelectableCards(char *, int), Ov002_LoadDuelField(void *);
extern int Ov002_CanPickCursorCard(char *), Ov002_OpenActionMenu(void *, int), Ov002_IsKind1SelectionActive(u16 *),
    Ov002_IsDialogBlocking(int *);
extern void Ov002_ConfirmFieldSelection(void *), Ov002_ToggleCardText(void *), Ov002_CancelFieldSelection(void *);
static void notify(void) {
    gOv002_CardInfo.flag = 1;
    data_ov002_022d1910.value = 0xffff;
}
static void move(Bits *p, const signed char *theirs, const signed char *ours) {
    int n = p->side == (gOv002_DuelInfo[1] ^ 1) ? theirs[p->kind] : ours[p->kind];
    p->side ^= n < 0;
    p->kind = n < 0 ? -1 - n : n;
    p->idx = 0;
}
static int cursor_x(PcFieldMenu *board) {
    Point p;
    Bits pos = {.raw = board->cursor};
    Ov002_GetBoardPosition(&p, (char *)board, pos.side, pos.kind, pos.idx);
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
            p->idx = Ov002_GetHandIndexAtX(&board->hands[p->side], cursor_x(board));
        } else if (((board->cursor >> 1) & 31) == 11) {
            p->kind = monster_column(p->side, cursor_x(board));
        }
        return;
    }
}
void Ov002_HandleBoardKeys(char *base) {
    PcFieldMenu *board = (void *)base;
    PcKeys keys = pc_read_keys();
    int busy, mode;
    memcpy(&busy, gOv002_DuelScene + 0xd4, 4);
    if (busy > 0)
        return;
    memcpy(&mode, gOv002_DuelScene + 0xc8, 4);

    Bits b = {.raw = board->cursor};
    int changed = 0;
    if (!(keys.current & 4)) {
        if (keys.repeat & 0x40)
            vertical(board, &b, gOv002_CursorDownAreas, gOv002_AreaInFront);
        if (keys.repeat & 0x80)
            vertical(board, &b, gOv002_AreaInFront, gOv002_CursorDownAreas);
        if (b.kind == 11) {
            int count = board->hands[b.side].count;
            if (count) {
                int index = b.idx;
                int step = b.side == (gOv002_DuelInfo[1] ^ 1) ? -1 : 1;
                if (keys.repeat & 0x20)
                    index -= step;
                if (keys.repeat & 0x10)
                    index += step;
                if (index < 0)
                    index = count - 1;
                if (index >= count)
                    index = 0;
                if (Ov002_ScrollHandToCard(&board->hands[b.side], index))
                    Ov002_RefreshSelectableCards(base, 0);
                b.idx = index;
                b.flag = 1;
            } else {
                b.idx = 0;
                b.flag = 0;
            }
        } else {
            if (keys.repeat & 0x20)
                move(&b, gOv002_BoardCursorMovesRight, gOv002_CursorLeftAreas);
            if (keys.repeat & 0x10)
                move(&b, gOv002_CursorLeftAreas, gOv002_BoardCursorMovesRight);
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
    PcActions *a = &gOv002_ActionMenu;
    if (changed || !a->active)
        return;
    if (keys.previous & ~keys.current & 1) {
        if (Ov002_CanPickCursorCard(base))
            Ov002_ConfirmFieldSelection(a);
        else
            Ov002_OpenActionMenu(a, 1);
    } else if (keys.pressed & 0x400)
        Ov002_ToggleCardText(a);
    else if (keys.pressed & 2) {
        if (mode)
            Ov002_ToggleCardText(a);
        else
            Ov002_CancelFieldSelection(a);
    } else if (keys.pressed & 0x300) {
        if (Ov002_IsKind1SelectionActive(&a->active)) {
            b.side = gOv002_DuelInfo[1];
            b.kind = 13;
            b.idx = 0;
            board->cursor = board->pressed = b.raw;
            notify();
            Ov002_ConfirmFieldSelection(a);
        } else if (!Ov002_IsDialogBlocking(gOv002_Dialog))
            Ov002_ToggleCardText(a);
    }
    if (!(keys.current & 4) || !(keys.pressed & 0xf0))
        return;
    unsigned char *options = (unsigned char *)&gSave + sizeof gSave.playTime;
    if (keys.pressed & 0x30)
        *options ^= 8;
    if (keys.pressed & 0xc0)
        *options ^= 16;
    Ov002_LoadDuelField(board);
    gOv002_CardInfo.active = 0;
}

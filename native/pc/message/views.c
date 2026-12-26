#include "views.h"
#include "game/ov002_duel.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
extern int data_020c9690, data_020c8e80, data_020c7ac0;
extern int Card_IsMonster(int), func_0202bcb0(int);
extern int Array_FindSorted(const void *, char *, int, int, int (*)(const void *, const void *));
BoardView data_020c9694[615];
BoardPopup data_020c8e84[57];
_Static_assert(offsetof(Ov002Duel, players[0].slots[0].flags) == 0x40 &&
                   offsetof(Ov002Duel, players[1].slots[0].flags) == 0x8a8,
               "EUR slot flags");
/* 022bde80, 022bdf20 and 022bdfb4 share the signed halfword comparator.
   Match Array_FindSorted's callback prototype for all three tables. */
static int compare_id(const void *a, const void *b) {
    int16_t x, y;
    memcpy(&x, a, sizeof x);
    memcpy(&y, b, sizeof y);
    return x - y;
}
static void *lookup(int id, void *rows, int count, int stride) {
    int16_t key = id;
    int index = Array_FindSorted(&key, rows, count, stride, compare_id);
    return (unsigned)index < (unsigned)count ? (char *)rows + index * stride : NULL;
}
const BoardTerrain *func_ov002_022bdf30(int id) {
    return lookup(id, data_020c7ac4, data_020c7ac0, sizeof(BoardTerrain));
}
const BoardView *func_ov002_022bddf0(int id) {
    return lookup(func_0202bcb0(id), data_020c9694, data_020c9690, sizeof(BoardView));
}
const BoardPopup *func_ov002_022bde90(int id) {
    return lookup(func_0202bcb0(id), data_020c8e84, data_020c8e80, sizeof(BoardPopup));
}
static int model_id(int id, int side, int slot) {
    if (!Card_IsMonster(id) && side >= 0 && slot >= 0) {
        if (slot >= 12)
            abort();
        if (!(data_ov002_022cf16c.players[side & 1].slots[slot].flags & 0x400))
            return 0x1362;
    }
    return id;
}
const BoardView *func_ov002_022b9420(BoardMessage *unused, int id, int fallback, int side, int slot) {
    (void)unused;
    id = model_id(id, side, slot);
    const BoardView *row = func_ov002_022bddf0(id);
    if (!fallback || row)
        return row;
    return func_ov002_022bddf0(Card_IsMonster(id) ? 0xfe0 : 0x1362);
}
const BoardPopup *func_ov002_022b94b8(BoardMessage *unused, int id, int fallback, int side, int slot) {
    (void)unused;
    const BoardPopup *row = func_ov002_022bde90(model_id(id, side, slot));
    if (!fallback || row)
        return row;
    return func_ov002_022bde90(0xfa7);
}
BoardAnimation data_020c7b44[615];
extern int data_020c7b40;
const BoardAnimation *func_ov002_022bdd54(int id) {
    return lookup(func_0202bcb0(id), data_020c7b44, data_020c7b40, sizeof(BoardAnimation));
}
const BoardAnimation *func_ov002_022b9388(int id, int fallback, int side, int slot) {
    id = model_id(id, side, slot);
    const BoardAnimation *row = func_ov002_022bdd54(id);
    if (!fallback || row)
        return row;
    return func_ov002_022bdd54(Card_IsMonster(id) ? 0xfe0 : 0x1362);
}

#include "views.h"
#include "game/ov002_duel.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
extern int gCardModelCount, gSummonViewCount, gFieldSpellCount;
extern int Card_IsMonster(int), Card_GetMonsterVisualId(int);
#include "sorted_array.h"
BoardView gCardModels[615];
BoardPopup gSummonViews[57];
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
const BoardTerrain *Ov002_FindFieldSpellEntry(int id) {
    return lookup(id, gFieldSpellKinds, gFieldSpellCount, sizeof(BoardTerrain));
}
const BoardView *Ov002_FindCardViewInfo(int id) {
    return lookup(Card_GetMonsterVisualId(id), gCardModels, gCardModelCount, sizeof(BoardView));
}
const BoardPopup *Ov002_FindSummonView(int id) {
    return lookup(Card_GetMonsterVisualId(id), gSummonViews, gSummonViewCount, sizeof(BoardPopup));
}
static int model_id(int id, int side, int slot) {
    if (!Card_IsMonster(id) && side >= 0 && slot >= 0) {
        if (slot >= 12)
            abort();
        if (!(gOv002_Duel.players[side & 1].slots[slot].flags & 0x400))
            return 0x1362;
    }
    return id;
}
const BoardView *Ov002_GetCardViewInfo(BoardMessage *unused, int id, int fallback, int side, int slot) {
    (void)unused;
    id = model_id(id, side, slot);
    const BoardView *row = Ov002_FindCardViewInfo(id);
    if (!fallback || row)
        return row;
    return Ov002_FindCardViewInfo(Card_IsMonster(id) ? 0xfe0 : 0x1362);
}
const BoardPopup *Ov002_GetSummonView(BoardMessage *unused, int id, int fallback, int side, int slot) {
    (void)unused;
    const BoardPopup *row = Ov002_FindSummonView(model_id(id, side, slot));
    if (!fallback || row)
        return row;
    return Ov002_FindSummonView(0xfa7);
}
BoardAnimation gMiniMonsterInfos[615];
extern int gMiniMonsterCount;
const BoardAnimation *Ov002_FindMiniMonsterInfo(int id) {
    return lookup(Card_GetMonsterVisualId(id), gMiniMonsterInfos, gMiniMonsterCount, sizeof(BoardAnimation));
}
const BoardAnimation *Ov002_GetMiniMonsterInfo(int id, int fallback, int side, int slot) {
    id = model_id(id, side, slot);
    const BoardAnimation *row = Ov002_FindMiniMonsterInfo(id);
    if (!fallback || row)
        return row;
    return Ov002_FindMiniMonsterInfo(Card_IsMonster(id) ? 0xfe0 : 0x1362);
}

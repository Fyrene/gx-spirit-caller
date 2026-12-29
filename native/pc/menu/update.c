/* EUR 022a215c, 022a28a0 and 021aff90 */
#include "menu.h"
#include "rewards.h"
#include "reply_value.h"
#include "controls.h"
#include "card_list.h"
#include "resources.h"
#include "game/ov002_duel.h"
#include <string.h>
extern unsigned char host_io[8192];
extern struct {
    char pad[0xd0];
    int state, busy;
} gOv002_DuelScene;
extern int Ov002_DoesDialogCaptureInput(void *), Ov002_IsDialogVisible(void *), Ov002_IsDialogBlocking(void *);
extern int Ov002_GetListSelectionLimit(void), Ov002_GetCardListCount(void), Ov002_GetListSelectionOrder(int);
extern int Ov002_GetRemainingRitualLevel(void);
extern void Ov002_UpdateDialogButton(PcMenuButton *);
static void remove_rank(int rank) {
    for (int i = 0; i < gOv002_CardList.count; i++) {
        int value = Ov002_GetListSelectionOrder(i);
        if (value == rank)
            Ov002_SetListSelectionOrder(i, 0);
        else if (value > rank)
            Ov002_SetListSelectionOrder(i, value - 1);
    }
}
static void confirm(PcMenu *s) {
    int *answer = &gOv002_Duel.dialogResult;
    switch (s->mode) {
    case 5:
        *answer = s->index + 1;
        Ov002_RequestDialogClose(s);
        break;
    case 6:
    case 9:
        s->mask |= 1 << (s->index + 1);
        if (++s->total >= (int)(s->bits & 65535)) {
            *answer = s->mask;
            Ov002_RequestDialogClose(s);
        }
        break;
    default:
        *answer = s->index;
        Ov002_RequestDialogClose(s);
        break;
    }
    if (s->mode >= 0)
        return;
    int v = -s->mode;
    if (v >= 75)
        *answer = Ov002_GetDisplayedListCardId(s, s->index);
    else if (v >= 72)
        *answer = s->total;
    else if (v > 6) {
        if (Ov002_GetListSelectionLimit() == 1)
            Ov002_SetListSelectionOrder(s->entries[s->index], ++s->total);
        *answer = s->total;
    } else if (v == 6) {
        int entry = s->entries[s->index];
        *answer = 1;
        Ov002_SetChosenListIndex(entry);
        Ov002_SetListSelectionOrder(entry, ++s->total);
    }
    Ov002_RequestDialogClose(s);
}
static void finish(PcMenu *s) {
    host_io[0x1001] &= ~0x4c;
    host_io[0x104a] |= 0x3f;
    gOv002_DuelScene.state = 0;
    s->active = 0;
    if (s->ids) {
        Memory_FreeBlock(s->ids);
        s->ids = NULL;
    }
    if (s->entries) {
        Memory_FreeBlock(s->entries);
        s->entries = NULL;
    }
    if (s->mode == 13) {
        Ov002_OpenDialog(s, 32, 0, s->bits);
        return;
    }
    if (s->mode == 11)
        for (int i = 0; i < s->count; i++)
            Ov002_MarkDuelBonusSeen(s->icons[i] - 4);
}
static void toggle(PcMenu *s) {
    int rank = Ov002_GetDisplayedListSelectionOrder(s, s->index);
    s->cursor = 0;
    if (rank) {
        remove_rank(rank);
        s->total--;
    } else if (s->total < Ov002_GetListSelectionLimit()) {
        Ov002_SetListSelectionOrder(s->entries[s->index], ++s->total);
        if (s->total == Ov002_GetListSelectionLimit()) {
            s->selection = 0;
            s->cursor = 1;
        } else if (s->index + 1 < Ov002_GetCardListCount() && !Ov002_GetDisplayedListSelectionOrder(s, s->index + 1))
            s->index++;
    }
    Ov002_DrawDialogChoice(s, s->index);
}
void Ov002_UpdateDialog(PcMenu *s) {
    if (!s->active)
        return;
    s->invalid = 0;
    if (s->closing && !s->fade) {
        finish(s);
        return;
    }
    for (int i = 0; i < s->options; i++)
        Ov002_UpdateDialogButton(s->buttons + i);
    if (s->closing)
        s->fade -= s->fade > 0;
    else if (Ov002_IsDialogVisible(s)) {
        s->fade += s->fade < (s->mode == 11 ? 12 : 16);
        if (Ov002_IsDialogBlocking(s))
            gOv002_DuelScene.state = 2;
    } else {
        s->fade -= s->fade > 4;
        gOv002_DuelScene.state = 0;
    }
    if (s->mode == 12) {
        if (!Ov002_GetSecondReplyValue())
            Ov002_RequestDialogClose(s);
        return;
    }
    if (s->mode == 32) {
        if (!Ov002_GetRemainingRitualLevel())
            Ov002_RequestDialogClose(s);
        return;
    }
    if (gOv002_DuelScene.busy <= 0) {
        if (Ov002_DoesDialogCaptureInput(s) && (Touch_IsHeld() || Touch_IsReleased())) {
            gOv002_DuelScene.state = 2;
            Ov002_HandleDialogTouch(s);
        } else if (gOv002_DuelScene.state == 2)
            Ov002_HandleDialogKeys(s);
    }
    if (s->mode == 11)
        Ov002_UpdateDuelResults(s);
    for (int i = 0; i < s->options; i++) {
        PcMenuButton *b = s->buttons + i;
        if (!b->f0 || !b->state)
            continue;
        if (b->state < 16)
            return;
        switch (s->mode) {
        case 11:
        case 0:
        case 1:
        case 2:
        case 4:
        case 7:
        case 8:
        case 13:
            gOv002_Duel.dialogResult = b->value;
            Ov002_RequestDialogClose(s);
            return;
        case 3:
        case 5:
        case 6:
        case 9:
            if (i == 1)
                confirm(s);
            else {
                s->index = (s->index + (i == 0 ? s->count - 1 : 1)) % s->count;
                Ov002_DrawDialogChoice(s, s->index);
            }
            return;
        case 10: {
            int step = (s->bits >> 20) & 15, min = (s->bits >> 16) & 15, max = s->bits >> 24;
            if (i == 1) {
                confirm(s);
                return;
            }
            if (!i) {
                s->index -= step;
                if (s->index < min)
                    s->index = min;
            } else {
                s->index += step;
                if (s->index > max)
                    s->index = max;
            }
            Ov002_DrawDialogChoice(s, s->index);
            return;
        }
        default:
            if (s->mode < 0) {
                if (i == 0)
                    confirm(s);
                else
                    toggle(s);
            }
            return;
        }
    }
}

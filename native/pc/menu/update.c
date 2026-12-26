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
} data_ov002_022d0f2c;
extern int func_ov002_022a16fc(void *), func_ov002_022a1784(void *), func_ov002_022a1870(void *);
extern int func_ov002_021afaf0(void), func_ov002_021afbc4(void), func_ov002_021aff78(int);
extern int func_ov002_022477d8(void);
extern void func_ov002_0229f3b4(PcMenuButton *);
static void remove_rank(int rank) {
    for (int i = 0; i < data_ov002_022cdc78.count; i++) {
        int value = func_ov002_021aff78(i);
        if (value == rank)
            func_ov002_021aff4c(i, 0);
        else if (value > rank)
            func_ov002_021aff4c(i, value - 1);
    }
}
static void confirm(PcMenu *s) {
    int *answer = &data_ov002_022cf16c.dialogResult;
    switch (s->mode) {
    case 5:
        *answer = s->index + 1;
        func_ov002_0229f788(s);
        break;
    case 6:
    case 9:
        s->mask |= 1 << (s->index + 1);
        if (++s->total >= (int)(s->bits & 65535)) {
            *answer = s->mask;
            func_ov002_0229f788(s);
        }
        break;
    default:
        *answer = s->index;
        func_ov002_0229f788(s);
        break;
    }
    if (s->mode >= 0)
        return;
    int v = -s->mode;
    if (v >= 75)
        *answer = func_ov002_022abf88(s, s->index);
    else if (v >= 72)
        *answer = s->total;
    else if (v > 6) {
        if (func_ov002_021afaf0() == 1)
            func_ov002_021aff4c(s->entries[s->index], ++s->total);
        *answer = s->total;
    } else if (v == 6) {
        int entry = s->entries[s->index];
        *answer = 1;
        func_ov002_021afb64(entry);
        func_ov002_021aff4c(entry, ++s->total);
    }
    func_ov002_0229f788(s);
}
static void finish(PcMenu *s) {
    host_io[0x1001] &= ~0x4c;
    host_io[0x104a] |= 0x3f;
    data_ov002_022d0f2c.state = 0;
    s->active = 0;
    if (s->ids) {
        Task_InvokeLocked(s->ids);
        s->ids = NULL;
    }
    if (s->entries) {
        Task_InvokeLocked(s->entries);
        s->entries = NULL;
    }
    if (s->mode == 13) {
        func_ov002_0229f9a4(s, 32, 0, s->bits);
        return;
    }
    if (s->mode == 11)
        for (int i = 0; i < s->count; i++) {
            /* EUR 022a2260 reads an unsigned halfword. A continuation is not
               another achievement. Its bit index would land in Sound_Start's
               buffer beyond the serialized save. Only mark primary rows. */
            if (!(s->icons[i] & 0x8000))
                func_ov002_022b0444(s->icons[i] - 4);
        }
}
static void toggle(PcMenu *s) {
    int rank = func_ov002_022ac028(s, s->index);
    s->cursor = 0;
    if (rank) {
        remove_rank(rank);
        s->total--;
    } else if (s->total < func_ov002_021afaf0()) {
        func_ov002_021aff4c(s->entries[s->index], ++s->total);
        if (s->total == func_ov002_021afaf0()) {
            s->selection = 0;
            s->cursor = 1;
        } else if (s->index + 1 < func_ov002_021afbc4() && !func_ov002_022ac028(s, s->index + 1))
            s->index++;
    }
    func_ov002_022a10fc(s, s->index);
}
void func_ov002_022a215c(PcMenu *s) {
    if (!s->active)
        return;
    s->invalid = 0;
    if (s->closing && !s->fade) {
        finish(s);
        return;
    }
    for (int i = 0; i < s->options; i++)
        func_ov002_0229f3b4(s->buttons + i);
    if (s->closing)
        s->fade -= s->fade > 0;
    else if (func_ov002_022a1784(s)) {
        s->fade += s->fade < (s->mode == 11 ? 12 : 16);
        if (func_ov002_022a1870(s))
            data_ov002_022d0f2c.state = 2;
    } else {
        s->fade -= s->fade > 4;
        data_ov002_022d0f2c.state = 0;
    }
    if (s->mode == 12) {
        if (!func_ov002_0226b3f0())
            func_ov002_0229f788(s);
        return;
    }
    if (s->mode == 32) {
        if (!func_ov002_022477d8())
            func_ov002_0229f788(s);
        return;
    }
    if (data_ov002_022d0f2c.busy <= 0) {
        if (func_ov002_022a16fc(s) && (Touch_IsHeld() || Touch_IsReleased())) {
            data_ov002_022d0f2c.state = 2;
            func_ov002_022a19a8(s);
        } else if (data_ov002_022d0f2c.state == 2)
            func_ov002_022a1e60(s);
    }
    if (s->mode == 11)
        func_ov002_022b2048(s);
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
            data_ov002_022cf16c.dialogResult = b->value;
            func_ov002_0229f788(s);
            return;
        case 3:
        case 5:
        case 6:
        case 9:
            if (i == 1)
                confirm(s);
            else {
                s->index = (s->index + (i == 0 ? s->count - 1 : 1)) % s->count;
                func_ov002_022a10fc(s, s->index);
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
            func_ov002_022a10fc(s, s->index);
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

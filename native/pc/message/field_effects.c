#include "states.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern char data_ov002_022d1410[], data_ov002_022ccfd8[], data_ov002_022ccfec[];
extern int data_ov002_022cd73c[];
extern void *func_ov002_022a6324(char *, int, int, int);
typedef struct {
    signed char active;
    unsigned char pad[9];
    uint16_t flags;
    int id;
} Face;
static Face selected(BoardCard b) {
    Face face;
    void *entry = func_ov002_022a6324(data_ov002_022d1410, b.side, b.slot, b.index);
    if (!entry)
        abort();
    memcpy(&face, entry, sizeof face);
    return face;
}
static void card_path(BoardPath *path, int id) {
    if ((unsigned)snprintf(path->name, sizeof path->name, data_ov002_022ccfd8, id) >= sizeof path->name)
        abort();
}
static void frame_path(BoardPath *path) {
    if ((unsigned)snprintf(path->name, sizeof path->name, "%s", data_ov002_022ccfec) >=
        sizeof path->name)
        abort();
}
static int advance(BoardMessage *s) {
    s->step++;
    s->timer = 1;
    return 1;
}
static int end_message(BoardMessage *s) {
    s->cooldown = 12;
    s->mode = 0;
    return 0;
}
static int wait_for(BoardMessage *s, int effect) {
    if (!pc_effect_active(effect))
        return advance(s);
    s->timer++;
    return 1;
}
int func_ov002_022bb6fc(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        unsigned flags = (selected(s->selected).flags >> 15) | (s->overlap ? 2 : 0);
        func_ov002_022bdb88(data_ov002_022d28fc, 0x35, flags, s->position, NULL);
        Sound_PlayEffect(0x93, -1, 0, 1);
        return advance(s);
    }
    case 1:
        return wait_for(s, 0x35);
    case 2:
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bb84c(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        Face f = selected(s->selected);
        func_ov002_022bdb88(data_ov002_022d28fc, 0x34, 0, s->position, NULL);
        card_path(s->paths + BOARD_ACTIVATION, f.active && !(f.flags & 0x4000) ? 0 : s->card_id);
        data_ov002_022d1af8.visible = 0;
        return advance(s);
    }
    case 1:
        if (s->timer == 15)
            Sound_PlayEffect(0x4e, -1, 0, 1);
        return wait_for(s, 0x34);
    case 2:
        data_ov002_022d1af8.visible = 1;
        s->reserved3[1] = 3;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bb9d8(BoardMessage *s) {
    switch (s->step) {
    case 0:
        func_ov002_022bdb88(data_ov002_022d28fc, 0x33, 0, s->position, NULL);
        card_path(s->paths + BOARD_ACTIVATION, s->card_id);
        frame_path(s->paths + BOARD_FRAME);
        data_ov002_022d1af8.visible = 0;
        return advance(s);
    case 1:
        if (s->timer == 15)
            Sound_PlayEffect(0x34, -1, 0, 1);
        return wait_for(s, 0x33);
    case 2:
        data_ov002_022d1af8.visible = 1;
        s->reserved3[1] = 3;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bbb18(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        Face f = selected(s->selected);
        func_ov002_022bdb88(data_ov002_022d28fc, 0x4b, 0, s->position, NULL);
        card_path(s->paths + 61, f.active ? f.id : 0xfe0);
        frame_path(s->paths + 62);
        data_ov002_022d1af8.visible = 0;
        s->unused[1] = 0;
        return advance(s);
    }
    case 1:
        if (s->timer == 33)
            Sound_PlayEffect(0x33, -1, 0, 1);
        if (s->timer == 45)
            s->unused[1] = 1;
        return wait_for(s, 0x4b);
    case 2:
        data_ov002_022d1af8.visible = 1;
        s->unused[1] = 0;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bd080(BoardMessage *s) {
    switch (s->step) {
    case 0:
        data_ov002_022d1af8.visible = 0;
        return advance(s);
    case 1:
        if (s->timer < 15)
            break;
        func_ov002_022bdb88(data_ov002_022d28fc, 0x38, s->selected.side, s->position, NULL);
        frame_path(s->paths + BOARD_ACTIVATION);
        return advance(s);
    case 2:
        if (s->timer == 10 || s->timer == 25 || s->timer == 40)
            Sound_PlayEffect(0x33, -1, 0, 1);
        return wait_for(s, 0x38);
    case 3:
        if (s->timer < 15)
            break;
        return advance(s);
    case 4:
        data_ov002_022d1af8.visible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bd2c4(BoardMessage *s) {
    switch (s->step) {
    case 0:
        s->effectSide = (uint16_t)s->value;
        s->effectKind = (unsigned)s->value >> 16;
        func_ov002_022bdb88(data_ov002_022d28fc, 0x4a,
                            (s->effectKind & 255) | (s->effectSide == data_ov002_022cd73c[1] ? 0 : 256),
                            s->position, NULL);
        frame_path(s->paths + BOARD_ACTIVATION);
        s->effectVisible = 1;
        return advance(s);
    case 1:
        if (s->timer == 60) {
            s->effectVisible = 0;
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        return wait_for(s, 0x4a);
    case 2:
        s->effectVisible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}

#include "script_player.h"
extern int func_ov002_022b867c(char *, int, int, int, void *);
extern void ScriptObject_SetValue(void *, int, int);
int func_ov002_022baf44(BoardMessage *s) { return pc_place_message(s, Sound_PlayEffect); }
int func_ov002_022bb074(BoardMessage *s) { return pc_activation_message(s, Sound_PlayEffect); }
static void locate(BoardMessage *s, BoardCard card, int *out) {
    func_ov002_022b867c((char *)s, card.side, card.slot, card.index, out);
}
int func_ov002_022bb294(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        if (s->timer < 15)
            break;
        Face f = selected(s->destination);
        int start[3], end[3];
        locate(s, s->source, start);
        locate(s, s->destination, end);
        func_ov002_022bdb88(data_ov002_022d28fc, 0x39, f.flags >> 15, start, end);
        void *obj = Script_FindObject(s->scripts[0], 1, 0);
        ScriptObject_SetValue(obj, 6, end[0]);
        ScriptObject_SetValue(obj, 7, end[1]);
        ScriptObject_SetValue(obj, 8, end[2] - 64);
        ScriptObject_SetValue(obj, 9, end[0]);
        ScriptObject_SetValue(obj, 10, 96);
        ScriptObject_SetValue(obj, 11, end[2] + 96);
        return advance(s);
    }
    case 1:
        if (s->timer == 60)
            Sound_PlayEffect(0x3c, -1, 0, 1);
        return wait_for(s, 0x39);
    case 2:
        return end_message(s);
    }
    s->timer++;
    return 1;
}
_Static_assert(offsetof(BoardMessage, recentCards) == 0xcb0 + 8 &&
                   offsetof(BoardMessage, nextCard) == 0xcc4 + 8,
               "five card ring");
int func_ov002_022bb4b8(BoardMessage *s) {
    int id = s->value ? 0x36 : 0x3a;
    switch (s->step) {
    case 0: {
        Face f = selected(s->selected);
        if (s->timer < 15)
            break;
        locate(s, s->selected, s->position);
        int flags = s->selected.slot == 11;
        if (!s->value)
            flags |= !f.active ? 4 : (f.flags & 0x8000) ? 2 : 0;
        func_ov002_022bdb88(data_ov002_022d28fc, id, flags, s->position, NULL);
        s->recentCards[s->nextCard++] = f.active ? f.id : 0xfe0;
        if (s->nextCard >= 5)
            s->nextCard = 0;
        s->unused[0] = 0;
        return advance(s);
    }
    case 1:
        if (s->timer == 3)
            Sound_PlayEffect(0x3f, -1, 0, 1);
        else if (s->timer == (s->value ? 25 : 45))
            s->unused[0] = 1;
        return wait_for(s, id);
    case 2:
        s->unused[0] = 0;
        s->reserved3[1] = 3;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bbe88(BoardMessage *s) {
    int id = s->variant ? 63 : 15;
    switch (s->step) {
    case 0: {
        if (s->timer < 15)
            break;
        unsigned count = s->value & 255, other = ((unsigned)s->value >> 16) & 255;
        if (count > 99)
            count = 99;
        if (other > 99) {
            other = 99;
            count = 0;
        }
        Face f = selected(s->selected);
        unsigned flags = count | (s->value & 0xff00 ? 0x100 : 0) | (f.flags & 0x8000 ? 0x200 : 0) |
                         (s->variant == 2 ? 0x400 : 0);
        func_ov002_022bdb88(data_ov002_022d28fc, id, (other << 16) | flags, s->position, NULL);
        data_ov002_022d1af8.visible = 0;
        return advance(s);
    }
    case 1:
        if (s->value & 0xff00) {
            if (s->timer == 27)
                Sound_PlayEffect(0x58, -1, 0, 1);
        } else if (s->timer == 72)
            Sound_PlayEffect(0x59, -1, 0, 1);
        return wait_for(s, id);
    case 2:
        data_ov002_022d1af8.visible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int func_ov002_022bc0b8(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        int flags = s->value;
        if (s->card_id == 0x169c) {
            flags = 20 - flags;
            if (flags > 98)
                flags = 98;
            else if (flags < 0)
                flags = 0;
        } else {
            if (flags > 99)
                flags = 99;
            else if (flags < 1)
                flags = 1;
        }
        int good = s->selected.slot < 16;
        if (!good)
            flags |= 0x100;
        else if (s->selected.slot < 4)
            flags |= 0x200;
        if (s->card_id == 0x169c)
            flags |= 0x400;
        func_ov002_022bdb88(data_ov002_022d28fc, 14, flags, s->position, NULL);
        card_path(s->paths + BOARD_ACTIVATION, s->card_id);
        data_ov002_022d1af8.visible = 0;
        s->off_board = !good;
        return advance(s);
    }
    case 1:
        if (s->card_id == 0x169c) {
            if (s->timer == 18)
                Sound_PlayEffect(0x5b, -1, 0, 1);
        } else if (s->timer == 48)
            Sound_PlayEffect(0x5d, -1, 0, 1);
        return wait_for(s, 14);
    case 2:
        data_ov002_022d1af8.visible = 1;
        s->off_board = 0;
        return end_message(s);
    }
    s->timer++;
    return 1;
}

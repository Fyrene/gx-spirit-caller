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

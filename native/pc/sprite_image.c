#include "script_sprite.h"
#include "game/scene2d.h"
#include <stdlib.h>
#include <string.h>

extern unsigned char host_io[8192];
extern int data_020c68f8;
extern unsigned data_020c68fc[23];

void func_020296b8(void *context) {
    PcScriptSprite *o = context;
    o->busy = 0;
}

int func_02029624(PcScriptSprite *o) {
    const char *name = o->single ? o->image.name : o->set.picture;
    if (name) {
        Request r = {.type = 2,
                     .a = o->target.a,
                     .b = o->target.b,
                     .sub = &o->target,
                     .callback = func_020296b8,
                     .arg = o};
        size_t n = strlen(name);
        if (n >= sizeof r.name)
            abort();
        memcpy(r.name, name, n + 1);
        if (r.a >= 0 || r.b >= 0) {
            func_02022b74(&r);
            o->busy = 1;
        }
    }
    return 1;
}

int func_0202928c(PcScriptSprite *o, const PcObjInput *arg) {
    PcScriptSprite next = {.state = o->state,
                           .screen = o->screen,
                           .image = *arg,
                           .position = arg->position,
                           .active = 1,
                           .visible = 1,
                           .single = 1,
                           .motion.id = -1};
    next.target.mode = o->screen ? 9 : 4;
    next.target.a = (arg->flags & 4) ? -1 : (int)arg->tile;
    next.target.b = (arg->flags & 8) ? -1 : (short)arg->palette;
    next.target.flag = arg->mode == 1;
    *o = next;
    host_io[(o->screen ? 4096 : 0) + 1] |= 16;
    return func_02029624(o);
}

int func_020294c0(PcScriptSprite *o) {
    unsigned size = o->image.size;
    if (size >= 12)
        abort();
    /* The first width and the other 23 dimensions have separate symbols.
     * Do not index through adjacent objects as the ARM reader does. */
    int width = size ? (int)data_020c68fc[size * 2 - 1] : data_020c68f8;
    int height = data_020c68fc[size * 2];
    int x = (o->position.x >> 4) - width / 2;
    int y = (o->position.y >> 4) - height / 2;
    unsigned color = o->image.mode;
    int offset = (width / 8) * (height / 8) * o->frame >> (color == 1 ? 1 : 2);
    unsigned palette = o->image.palette >> (color == 1 ? 9 : 5);
    Sprite *s = SpriteList_Add(o->screen ? 2 : 1, o->slot);
    if (!s)
        abort();
    s->attr01 = ((size & 12) << 12) | (size << 30) | (y & 255) | (color << 13) |
                ((unsigned)o->blend << 10) | ((x & 511) << 16);
    s->attr2 = ((o->image.tile >> 7) + offset) | ((unsigned)o->priority << 10) | (palette << 12);
    return 1;
}

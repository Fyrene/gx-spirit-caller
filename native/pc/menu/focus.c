#include "menu.h"
#include <nnsys/g2d.h>

typedef struct {
    char pad[4];
    int f4;
    char pad8[0x2c];
    int f34;
} ObjA16;
typedef struct {
    unsigned attr;
    unsigned short tile, pad;
} Sprite;
extern unsigned int Touch_IsHeld(void);
extern int func_ov002_022a16b0(ObjA16 *s);
extern char data_ov002_022d0f98[];
extern struct {
    char pad[0xd0];
    int state;
} data_ov002_022d0f2c;
extern struct {
    char pad[0xcf8];
    int x;
} data_ov002_022d016c;
extern struct {
    char pad[0x38];
    unsigned flags;
} gSharedState;
static inline void sprite(Sprite *o, int x, int y, int t) {
    o->attr = ((x & 511) << 16) | ((y & 255) | 0x80000000);
    o->tile = t / 128 | 0xa000;
}
static inline int active(PcMenuButton *b) {
    if (b->f0 && b->state)
        return 1;
    return 0;
}
void func_ov002_022a2b2c(PcMenu *s) {
    struct {
        PcMenuPoint q, p;
        Sprite o;
    } coords = {0};
    PcMenuPoint r;
    int a, b;
    if (s->fade < 8)
        return;
    if (s->redraw)
        func_ov002_0229f7e8(s);
    if (data_ov002_022d0f2c.state != 2)
        return;
    if (s->mode == 4) {
        int y = func_ov002_022a16b0((ObjA16 *)s) + s->row * 8;
        int x = data_ov002_022d016c.x * 4 + 4;
        sprite(&coords.o, x * 8, y, 0xb980);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &coords.o, 1);
        if (s->selection < 0)
            return;
        if (Touch_IsHeld() && !s->buttons[s->selection].f4)
            return;
        {
            PcMenuButton *button = &s->buttons[s->selection];
            int enabled = active(button);
            if (enabled)
                a = !(s->buttons[s->selection].state & 4);
            else
                a = s->buttons[s->selection].f4;
        }
        {
            PcMenuPoint temp;
            func_ov002_0229f354(&temp, &s->buttons[s->selection]);
            coords.p = temp;
        }
        {
            int y = coords.p.y + func_ov002_022a16b0((ObjA16 *)s) - 16;
            int x = coords.p.x - 16;
            sprite(&coords.o, x, y, (a + 1) * 512 + 0xb980);
        }
        NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &coords.o, 1);
        return;
    }
    switch (s->mode) {
    case 5:
    case 6:
    case 9:
        if (s->invalid)
            break;
        {
            PcMenuPoint temp;
            func_ov002_022a2a40(&temp, s, s->index);
            coords.q = temp;
        }
        {
            int y = coords.q.y + func_ov002_022a16b0((ObjA16 *)s) - 16;
            int x = coords.q.x - 16;
            sprite(&coords.o, x, y, 0xc980);
        }
        NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &coords.o, 1);
        if (s->total) {
            int i;
            for (i = 0; i < 20; i++)
                if (s->mask & (1 << (i + 1)))
                    break;
            {
                PcMenuPoint temp;
                func_ov002_022a2a40(&temp, s, i);
                coords.q = temp;
            }
            {
                int y = coords.q.y + func_ov002_022a16b0((ObjA16 *)s) - 16;
                int x = coords.q.x - 16;
                coords.o.attr = (coords.o.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
            }
            NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &coords.o, 1);
        }
        break;
    case 11:
        return;
    }
    if (s->mode < 0 && s->cursor != 1)
        return;
    if (s->selection < 0)
        return;
    if (Touch_IsHeld() && !s->buttons[s->selection].f4)
        return;
    a = s->mode == 7 ? 48 : 32;
    b = s->mode == 7 || s->mode == 4 ? 32 : 24;
    {
        PcMenuPoint temp;
        func_ov002_0229f354(&temp, &s->buttons[s->selection]);
        r = temp;
    }
    {
        int tile = ((!(gSharedState.flags & 16) << 10) + 0xb980) / 128;
        int y = r.y + func_ov002_022a16b0((ObjA16 *)s) - b / 2 - 1;
        int x = r.x - a / 2 - 1;
        coords.o.attr = ((x & 511) << 16) | ((y & 255) | 0xc0004000);
        coords.o.tile = tile | 0xa000;
    }
    NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &coords.o, 1);
}

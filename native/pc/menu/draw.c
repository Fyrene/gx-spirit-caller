#include "menu.h"
extern unsigned char host_io[8192];
#include <nitro/g2.h>
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    char pad[4];
    int f4;
    char pad8[0x2c];
    int f34;
} ObjA16;
typedef struct {
    int keys[0x35], vals[0x35];
} Tbl;
typedef struct {
    u32 attr;
    u16 tile, pad;
} Sprite;
typedef struct {
    char pad[4];
    unsigned lo : 3;
    unsigned b2 : 2;
} Glob;
extern Glob gSave;
extern struct {
    unsigned short key : 13;
    unsigned short rest : 3;
    u16 pad;
} gOv002_DuelCardRecords[];
extern Tbl gOv002_SmallCardCache;
extern char gOv002_BoardOamManager[];
extern struct {
    int f0, f4;
} gOv002_CardRotationAffines;
extern int Ov002_GetRemainingRitualLevel(void);
#include "reply_value.h"
extern int Ov002_AcquireSmallCardTiles(Tbl *, int);
extern void Ov002_DrawDialogChoice(PcMenu *, int);
extern int Ov002_GetDialogTop(ObjA16 *);
extern void Ov002_DrawDuelResults(PcMenu *);
static inline int active(PcMenuButton *p) {
    if (p->f0 && p->state)
        return 1;
    return 0;
}

static inline int frame(PcMenuButton *p) {
    int v;
    if (active(p))
        v = !(p->state & 4);
    else
        v = p->f4;
    return v;
}
static inline void pos(Sprite *p, int x, int y) {
    p->attr = (p->attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
}
static inline void tile(Sprite *p, int t) { p->tile = (p->tile & ~0x3ff) | t; }
static inline void set(Sprite *p, int x, int y, int t) {
    pos(p, x, y);
    tile(p, t);
}
static inline u32 pack(int x, int y) {
    u32 mask = 511;
    return (mask & x) | ((mask << 16) & ((u32)y << 16));
}
void Ov002_DrawDialog(PcMenu *s) {
    struct {
        PcMenuPoint p;
        Sprite o;
    } coords = {0};
    Sprite o = {0};
    int j, i, y, x;
    if (!s->active)
        return;
    Ov002_DrawDialogCursor(s);
    switch (s->mode) {
    case 7:
        if (s->fade < 8)
            break;
        {
            u16 flag = s->bits >> 16;
            {
                u32 t = (u32)Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache,
                                                 gOv002_DuelCardRecords[(u16)s->bits].key) >>
                        7;
                coords.o.attr = 0x80002400;
                coords.o.tile = t;
            }
            {
                PcMenuPoint t;
                int enabled;
                Ov002_GetDialogButtonCentre(&t, &s->buttons[0]);
                x = t.x;
                y = t.y;
                enabled = active(&s->buttons[0]);
                coords.p.x = x;
                coords.p.y = y;
                if (enabled)
                    j = !(s->buttons[0].state & 4);
                else
                    j = s->buttons[0].f4;
            }
            y = coords.p.y + Ov002_GetDialogTop((ObjA16 *)s) - 16;
            y += j;
            j = frame(&s->buttons[0]);
            x = coords.p.x - 16 + j;
            pos(&coords.o, x, y);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &coords.o, 1);
            {
                PcMenuPoint t;
                int y, x, enabled;
                Ov002_GetDialogButtonCentre(&t, &s->buttons[1]);
                x = t.x;
                y = t.y;
                enabled = active(&s->buttons[1]);
                coords.p.x = x;
                coords.p.y = y;
                if (enabled)
                    j = !(s->buttons[1].state & 4);
                else
                    j = s->buttons[1].f4;
            }
            y = coords.p.y + Ov002_GetDialogTop((ObjA16 *)s) - 17;
            y += j;
            j = frame(&s->buttons[1]);
            x = coords.p.x - 16 + j;
            pos(&coords.o, x, y);
            coords.o.attr =
                ((u32)gOv002_CardRotationAffines.f4 << 25) | (0x100 | (coords.o.attr & 0xc1fffcff));
            if (flag == 0)
                tile(&coords.o, (u32)Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache, 0) >> 7);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &coords.o, 1);
        }
        break;
    case 3: {
        int i, loopx, spacing;
        if (s->fade < 8)
            break;
        o.attr = 0x80006400;
        o.tile = 0x1000;
        spacing = s->count < 4 ? 64 : 42;
        x = spacing * s->index + 32;
        y = Ov002_GetDialogTop((ObjA16 *)s) + (s->row << 3);
        set(&o, x, y, 0x19b);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
        y = Ov002_GetDialogTop((ObjA16 *)s) + (s->row << 3);
        pos(&o, x + 32, y);
        tile(&o, 0x19f);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
        for (i = s->index + 1; i < s->count; i++) {
            loopx = i * spacing + 32;
            y = Ov002_GetDialogTop((ObjA16 *)s) + (s->row << 3);
            pos(&o, loopx, y);
            tile(&o, 0x193);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
            y = Ov002_GetDialogTop((ObjA16 *)s) + (s->row << 3);
            pos(&o, loopx + 32, y);
            tile(&o, 0x197);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
        }
        {
            int k, loopx;
            for (k = s->index - 1; k >= 0; k--) {
                loopx = k * spacing + 32;
                y = Ov002_GetDialogTop((ObjA16 *)s) + (s->row << 3);
                pos(&o, loopx, y);
                tile(&o, 0x193);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
                y = Ov002_GetDialogTop((ObjA16 *)s) + (s->row << 3);
                pos(&o, loopx + 32, y);
                tile(&o, 0x197);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
            }
        }
        break;
    }
    case 11:
        Ov002_DrawDuelResults(s);
        break;
    case 12:
        if (s->fade < 8)
            break;
        if (s->index == Ov002_GetSecondReplyValue())
            break;
        s->index = Ov002_GetSecondReplyValue();
        Ov002_DrawDialogChoice(s, s->index);
        break;
    case 32: {
        u32 i;
        j = Ov002_GetRemainingRitualLevel();
        for (i = 0; (u32)i < s->bits - j; i++) {
            ((u16 *)G2S_GetBG3ScrPtr() + i)[13] = s->icons[66];
            ((u16 *)G2S_GetBG3ScrPtr() + i)[45] = s->icons[67];
        }
        for (; (u32)i < s->bits; i++) {
            ((u16 *)G2S_GetBG3ScrPtr() + i)[13] = s->icons[64];
            ((u16 *)G2S_GetBG3ScrPtr() + i)[45] = s->icons[65];
        }
        break;
    }
    }
    if (s->mode < 0)
        Ov002_DrawCardListStrip(s);
    for (i = 0; i < s->options; i++)
        Ov002_DrawDialogButton(&s->buttons[i]);
    y = (!(gSave.b2 & 2) << 4) + 0x58 - (s->f34 << 3) / 2;
    if (s->mode == 11) {
        if (s->scroll > 0)
            s->f3c = 1;
        *(volatile u32 *)(host_io + 0x1018) = (((u32)(s->scroll - 17) << 16) & 0x01ff0000) | 0x1ef;
        G2x_SetBlendAlpha_(host_io + 0x1050, 8, 63, s->fade, 16 - s->fade);
    } else {
        *(volatile u32 *)(host_io + 0x1018) = (((u32)-y << 16) & 0x01ff0000);
        G2x_SetBlendAlpha_(host_io + 0x1050, 12, 63, s->fade, 16 - s->fade);
    }
    if (s->mode == 32) {
        *(volatile u32 *)(host_io + 0x101c) = pack(((int)gSave.b2 % 2 ? 24 : 0) - 4, -y);
    } else if (s->mode == 11)
        *(volatile u32 *)(host_io + 0x101c) = 0;
    else
        *(volatile u32 *)(host_io + 0x101c) = ((u32)-y << 16) & 0x01ff0000;
    {
        u32 f = (*(volatile u32 *)(host_io + 0x1000) & 0x1f00) >> 8;
        f &= ~12;
        if (s->fade < 8) {
            *(volatile u32 *)(host_io + 0x1000) =
                (*(volatile u32 *)(host_io + 0x1000) & ~0x1f00) | ((f | 8) << 8);
        } else {
            *(volatile u32 *)(host_io + 0x1000) =
                (*(volatile u32 *)(host_io + 0x1000) & ~0x1f00) | ((f | 12) << 8);
            s->redraw = 0;
        }
    }
}

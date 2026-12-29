#include "sprite.h"
#include <string.h>
extern "C" u32 Card_GetType(int card);
extern "C" u32 Card_GetAttribute(int card);
extern "C" u32 Card_GetIcon(int card);
extern "C" int Card_IsMonster(int card);
extern "C" int Ov002_GetListSelectionLimit(void);
extern "C" int Ov002_GetCardListCount(void);
extern "C" int Ov002_AcquireSmallCardTiles(CardTiles *table, int card);
extern "C" int Ov002_GetDialogTop(PcMenu *menu);
extern "C" int gSharedState[];
extern "C" CardTiles gOv002_SmallCardCache;
extern "C" u8 host_palette[2048];

static void write_colour(unsigned offset, u16 value) {
    memcpy(host_palette+offset,&value,sizeof value);
}

/* Draw the sort buttons, the visible cards with their marks, and the slider. */
extern "C" void Ov002_DrawCardListStrip(PcMenu *p) {
    int c[6], icons[7];
    Sprite s{};
    int i, row;
    int selected, count, a;
    if (p->fade < 8) return;
    if (p->redraw) Ov002_LoadCardListSprites(p);
    s.attr = 0x40002400;
    s.tile = 0x1000;
    for (i = 0, row = 0; i < 7; i++) {
        setPosition(&s, row + 60, Ov002_GetDialogTop(p) + 24);
        setTile(&s, 0xc380 + i * 256);
        drawSprite(&s);
        row += 24;
    }
    s.attr = 0x80006400;
    s.tile = 0x3183;
    selected = -1;
    if (p->cursor >= 2) {
        selected = p->cursor - 2;
        if (gSharedState[14] & 4) {
            setPosition(&s, selected * 24 + 32, Ov002_GetDialogTop(p) + 24);
            drawSprite(&s);
        }
    }
    if (selected != p->sort) {
        setPosition(&s, p->sort * 24 + 32, Ov002_GetDialogTop(p) + 24);
        drawSprite(&s);
    }
    s.attr = 0x80002400;
    s.tile = 0;
    count = Ov002_GetCardListCount() > 6 ? 6 : Ov002_GetCardListCount();
    for (a = 0; a < count; a++) {
        PcMenuPoint pos;
        Ov002_GetDialogChoicePosition(&pos, p, a);
        int index, y, id, flags, special, kind;
        index = p->scroll + a;
        y = pos.y + Ov002_GetDialogTop(p);
        id = Ov002_GetDisplayedListCardId(p, index);
        flags = Ov002_GetDisplayedListCardFlags(p, index);
        special = (flags & 0x8000) != 0;
        kind = Ov002_GetDisplayedListCardArea(p, index);
        /* how many copies, digit by digit from the right */
        if ((Ov002_GetListSelectionLimit() > 1 || p->mode == -72) && Ov002_GetDisplayedListSelectionOrder(p, index)) {
            Sprite n{};
            int x = pos.x + 2;
            int value = Ov002_GetDisplayedListSelectionOrder(p, index) % 100;
            int ny = y + 5;
            setSprite(&n, pos.x + 2, ny, 0x400, 0x5000, 0x3600 + ((value % 10) << 7));
            drawSprite(&n);
            while (value >= 10) {
                value /= 10;
                x -= 4;
                setPosition(&n, x, ny);
                setTile(&n, 0x3600 + ((value % 10) << 7));
                drawSprite(&n);
            }
            setAttr(&n, pos.x - 16, y - 16, 0x80000400);
            n.tile = 0x3000 | ((0xda80 + (((gSharedState[14] & 16) > 0) << 9)) / 128);
            drawSprite(&n);
        }
        /* the frame round the chosen card, its two colours pulsing */
        if (index == p->index && p->invalid == 0) {
            int j, fade;
            Sprite h{};
            setAttr(&h, pos.x - 16, y - 16, 0x80000400);
            h.tile = 0xb000;
            drawSprite(&h);
            if (special) {
                c[0] = 31; c[1] = 24; c[2] = 28;
                c[3] = 31; c[4] = 3; c[5] = 18;
            } else {
                c[0] = 0; c[1] = 31; c[2] = 30;
                c[3] = 0; c[4] = 14; c[5] = 31;
            }
            if (p->cursor == 0) {
                int delta = (gSharedState[14] & 31) - 8;
                fade = (delta < 0 ? -delta : delta) << 5;
                if (fade >= 256) fade = 256;
                for (j = 0; j < 6; j++) c[j] = 31 + (((c[j] - 31) * fade) >> 8);
            }
            write_colour(0x77e, c[0] | (c[1] << 5) | (c[2] << 10));
            write_colour(0x77c, c[3] | (c[4] << 5) | (c[5] << 10));
        }
        setPosition(&s, pos.x - 16, y - 16);
        s.tile = (s.tile & ~0x3ff) | ((u32)Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache, id) >> 7);
        drawSprite(&s);
        /* the property the list is sorted by */
        {
            int by = y + 15;
            Sprite b{};
            switch (p->sort) {
            case 0: case 1: case 5:
                b.attr = 0x80006400 | (by & 255) | ((u32)((pos.x - 16) & 511) << 16);
                b.tile = 0x6000 | ((0xde80 + a * 512) / 128);
                drawSprite(&b);
                break;
            case 2: case 3: case 4:
                if (Card_IsMonster(id)) {
                    b.attr = 0x80006400 | (by & 255) | ((u32)((pos.x - 16) & 511) << 16);
                    b.tile = 0x1000 | ((0xde80 + a * 512) / 128);
                    drawSprite(&b);
                }
                break;
            case 6: case 7:
                setSprite(&b, pos.x - 8, by, 0x40002400, 0x1000, 0);
                if (p->sort == 6) {
                    if (Card_GetAttribute(id)) {
                        int tile = (((int)(Card_GetAttribute(id) - 1) << 8) + 0xea80) / 128;
                        b.tile = (b.tile & ~0x3ff) | tile;
                        drawSprite(&b);
                    }
                } else if (Card_IsMonster(id)) {
                    int tile = (((int)(Card_GetType(id) - 1) << 8) + 0xf380) / 128;
                    b.tile = (b.tile & ~0x3ff) | tile;
                    drawSprite(&b);
                } else if (Card_GetIcon(id)) {
                    int tile = (((int)(Card_GetIcon(id) - 1) << 8) + 0x10880) / 128;
                    b.tile = (b.tile & ~0x3ff) | tile;
                    drawSprite(&b);
                }
                break;
            }
        }
        /* its marks: the first one stays, the others take turns */
        {
            int by = y - 30, n, j;
            Sprite b{};
            b.attr = 0x40002400;
            b.tile = 0x1000;
            if (flags & 63) {
                n = 0;
                if (flags & 1) icons[n++] = 0xd380;
                else icons[n++] = ((kind - 11) * 256) + 0xce80;
                if (flags & 0x80) icons[n++] = 0xd480;
                if (flags & 0x40) icons[n++] = 0xd580;
                if (flags & 0x300) icons[n++] = 0xd680;
                if (flags & 0x400) icons[n++] = 0xd780;
                if (flags & 0x800) icons[n++] = 0xd880;
                if (flags & 0x1000) icons[n++] = 0xd980;
                if (n > 2) {
                    int pick = (gSharedState[14] >> 5) % (n - 1);
                    icons[1] = icons[pick + 1];
                    n = 2;
                }
                for (j = 0; j < n; j++) {
                    int x = pos.x - (n << 3) + j * 15;
                    setPosition(&b, x + 1, by);
                    setTile(&b, icons[j]);
                    drawSprite(&b);
                }
            }
            b.attr = (b.attr & 0x3fff3fff) | 0x80004000;
            setPosition(&b, pos.x - 16, by);
            setTile(&b, 0xca80 + (special << 9));
            drawSprite(&b);
        }
    }
    pc_draw_menu_slider(p);
}

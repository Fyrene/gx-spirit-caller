#include "actions.h"
#include "menu.h"
#include "game/scene2d.h"
#include "field_menu.h"
#include "card_text.h"
#include <nitro/fx_mtx.h>
#include <nnsys/g2d.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
_Static_assert(sizeof(PcActions) == 72, "022d1a9c panel");
extern char data_ov002_022cc764[], data_ov002_022d0f98[], data_ov002_022d1410[];
extern char data_ov002_022cc6d8[], data_ov002_022cc6ec[], data_ov002_022cc70c[], data_ov002_022cc6c8[],
    data_ov002_022cc6d4[], data_ov002_022cc6f4[], data_ov002_022cc6d0[], data_ov002_022cc6fc[],
    data_ov002_022cc704[], data_ov002_022cc6dc[], data_ov002_022cc6cc[];
static const char *const names[11] = {data_ov002_022cc6d8, data_ov002_022cc6ec, data_ov002_022cc70c,
                                      data_ov002_022cc6c8, data_ov002_022cc6d4, data_ov002_022cc6f4,
                                      data_ov002_022cc6d0, data_ov002_022cc6fc, data_ov002_022cc704,
                                      data_ov002_022cc6dc, data_ov002_022cc6cc};
extern struct {
    char reserved[0xc8];
    int focus, card, state;
} data_ov002_022d0f2c;
extern int func_ov002_022ae284(int);
extern unsigned Touch_IsHeld(void);
extern void func_ov002_022a6e04(PcMenuPoint *, char *, int, int, int);

void func_ov002_022ae2e0(void *cache, int slot, int target) {
    (void)cache;
    if (target > 10)
        return;
    if (target < 0 || (unsigned)slot >= 3)
        abort();
    char path[32];
    int n = snprintf(path, sizeof path, data_ov002_022cc764, names[target]);
    if (n < 0 || (size_t)n >= sizeof path)
        abort();
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = File_Load(path, 4, 0);
    b.layer = 9;
    b.tileOffset = 0x4080 + slot * 2048;
    b.paletteOffset = -1;
    GraphicsLoad_Run(&b);
    Task_Invoke(b.file);
}
void func_ov002_022af1f0(PcActions *s) {
    if (s->selected < 0)
        return;
    if (s->selected >= 3)
        abort();
    s->width = pc_sprite_label(GameText_Get(s->entries[s->selected] + 0x386), 0x5c80, 12, 3);
}

static void send(unsigned attr, unsigned style, int x, int y, unsigned offset) {
    Sprite sprite = {.attr01 = attr | ((unsigned)(x & 511) << 16) | (y & 255),
                     .attr2 = style | (offset >> 7)};
    NNS_G2dEntryOamManagerOam(data_ov002_022d0f98, &sprite, 1);
}

static void expanded(PcActions *s, PcMenuPoint p) {
    if ((unsigned)s->shrink > 8)
        abort();
    int scale = 0x9000 / (9 - s->shrink);
    struct Mtx22 m;
    func_0208b0f0(&m, scale, scale);
    unsigned affine = NNS_G2dEntryOamManagerAffine(data_ov002_022d0f98, &m);
    int width = 0x19000 / scale, adjust = -(33 - width) / 2, y = p.y - 14 - width - (32 - width) / 2;
    if (s->delay == 1)
        func_ov002_022af1f0(s);
    if ((!Touch_IsHeld() || s->pressed) && s->selected >= 0 && !s->shrink) {
        int x = p.x - s->count * 25 / 2 + s->selected * 25;
        send(0x80000000, 0x1000, x + adjust, y, (gSharedState.frame & 16) ? 0x5880 : 0x5a80);
        if (y >= 12 && !s->delay) {
            x += 12;
            if (x - s->width / 2 < 0)
                x = s->width / 2;
            if (x + s->width / 2 >= 256)
                x = 256 - s->width / 2;
            for (int i = 0; i < 3; i++)
                send(0x80004000, 0x7000, x - s->width / 2 + 32 * i, y - 12, 0x5c80 + i * 256);
        }
    }
    for (int i = 0; i < s->count; i++) {
        int blink = 0;
        if (s->selected == i && (s->pressed || s->blink))
            blink = 1 - (s->blink / 2) % 2;
        int tile = func_ov002_022ae374(s, s->entries[i]);
        send(0x80002100 | (affine << 25), 0x2000, p.x - width * s->count / 2 + i * width + adjust, y,
             tile + blink * 1024);
    }
    if (s->shrink)
        s->shrink--;
    if (s->delay)
        s->delay--;
}
void func_ov002_022af304(void *arg) {
    PcActions *s = arg;
    for (int i = 0; i < 3; i++)
        s->age[i]++;
    unsigned layout = (*((unsigned char *)&gSave + sizeof gSave.playTime) >> 3) & 3;
    int x = (layout & 1) ? 231 : 0, y = 171 - (layout / 2) * 16;
    if (!s->active) {
        send(0x80002000, 0x2400, x, y, 0x6f80 + (s->preference == 2) * 1024);
        send(0x80002000, 0x2400, x, y - 21, 0x7780 + (s->preference == 3) * 1024);
        return;
    }
    if ((unsigned)s->count > 3)
        abort();
    unsigned cursor = ((PcFieldMenu *)data_ov002_022d1410)->cursor;
    PcMenuPoint p;
    func_ov002_022a6e04(&p, data_ov002_022d1410, cursor & 1, (cursor >> 1) & 31, (cursor >> 6) & 255);
    if (data_ov002_022d0f2c.state != 1) {
        for (int i = 0; i < s->count; i++)
            send(0x40000000, 0x6000, p.x - s->count * 6 + 12 * i, p.y - 26,
                 0x3b00 + s->entries[i] * 128);
    } else
        expanded(s, p);
    int selected = (s->preference == 0 && s->pressed) | data_ov002_022d0f2c.focus;
    send(0x80002000, 0x2400, x, y, 0x5f80 + selected * 1024);
    if (func_ov002_022ae284(0))
        send(0x80002000, 0x2400, x, y - 21, 0x7f80 + (s->preference == 4 && s->pressed) * 1024);
    if (CardText_HasMore())
        send(0x80002000, 0x2400, 231, y - 155, 0x6780 + (s->preference == 1 && s->pressed) * 1024);
}

#include "menu.h"
#include "graphics.h"
#include "reaction_step.h"
#include <nitro/gx.h>
#include <nitro/g2.h>
#include <string.h>
#include <stdlib.h>

extern int Link_GetKind(void), func_0201174c(void), func_ov002_021afbc4(void),
    func_ov002_022a1870(void *);
extern char data_ov002_022cbc20[];
extern int data_ov002_022cd73c[], data_ov002_022cd744[];
extern unsigned char host_io[8192];
extern struct {
    unsigned char reserved[0xc8];
    int focus, card;
    int state, busy, unused, delay;
} data_ov002_022d0f2c;
extern struct {
    unsigned char reserved[0x38];
    int preference;
    int rest[3];
} data_ov002_022d1a9c;
extern void func_ov002_022ae9c0(void *, u16);

static void reset_layers(int mode) {
    GXS_SetGraphicsMode(0);
    u8 *sub = host_io + 4096;
    u16 bg2 = (sub[12] & 0x40) | ((mode < 0 || mode == 11) ? 0x1e10 : 0x1e90);
    u16 bg3 = (sub[14] & 0x40) | 0x1f90;
    memset(sub + 24, 0, 4);
    memcpy(sub + 12, &bg2, 2);
    memset(G2S_GetBG2CharPtr(), 0, 64);
    memset(G2S_GetBG2ScrPtr(), 0, 2048);
    memset(sub + 28, 0, 4);
    memcpy(sub + 14, &bg3, 2);
    memset(G2S_GetBG3ScrPtr(), 0, 2048);
}
static void arrows(PcMenu *m, int y, int base) {
    func_ov002_0229f088(m->buttons, 7, y, 16, base, 0);
    func_ov002_0229f088(m->buttons + 1, 14, y, 0, base + 0xc00, 0);
    func_ov002_0229f088(m->buttons + 2, 21, y, 17, base + 0x1800, 0);
    m->options = 3;
    m->selection = 1;
    m->f40 = 1;
}
static void result(PcMenu *m) {
    Ov002Duel *duel = &data_ov002_022cf16c;
    if ((func_0201174c() || duel->duelKind == 3) && duel->winner != 1) {
        m->active = 0;
        return;
    }
    /* The flag is the last word before the shared reward fields. */
    u32 flags;
    memcpy(&flags, gSharedState.padd58 + sizeof gSharedState.padd58 - 4, 4);
    if (data_ov002_022cd744[data_ov002_022cd73c[1]] == 1 && !(flags & 2)) {
        m->active = 0;
        return;
    }
    u8 *sub = host_io + 4096;
    sub[0x49] |= 0x3f;
    sub[0x4a] = (sub[0x4a] & 0xc0) | 0x3b;
    sub[0x42] = 0xde;
    sub[0x43] = 0x10;
    sub[0x46] = 0x77;
    sub[0x47] = 0x11;
    sub[1] |= 0x40;
    func_ov002_022a04b0(m, 0);
    func_ov002_022b1570(m);
    memset(m->work, 0, sizeof m->work);
    func_ov002_0229f088(m->buttons, 13, 20, 9, 0xd040, 1);
    m->options = 1;
    m->selection = 0;
    m->bits = 0;
    if (Link_GetKind() == 2) {
        gSave.wifiExperience += gSharedState.wifiExperience;
        gSave.experience += gSharedState.experience;
        gSave.points += gSharedState.points;
        gSharedState.wifiExperience = gSharedState.experience = gSharedState.points = 0;
    }
    data_ov002_022d0f2c.delay = 0x708;
}

void func_ov002_0229f9a4(PcMenu *m, int mode, uintptr_t text, unsigned bits) {
    Ov002Duel *duel = &data_ov002_022cf16c;
    if (mode == 2 && !pc_offer_message(data_ov002_022d1a9c.preference, bits)) {
        duel->dialogResult = 0;
        return;
    }
    m->active = 1;
    m->mode = mode;
    m->bits = bits;
    m->choice = m->fade = m->closing = m->f40 = m->index = 0;
    m->selection = -1;
    m->count = m->scroll = m->total = m->mask = m->f50 = m->f54 = 0;
    PcSliderState *bar = pc_menu_slider(m);
    bar->choice = 0;
    bar->mode = -1;
    bar->active = 0;
    bar->position = 0;
    if (data_ov002_022d0f2c.busy < 16)
        data_ov002_022d0f2c.busy = 16;
    reset_layers(mode);
    func_ov002_022a0e60(m, text);
    m->redraw = 1;
    m->options = 0;
    m->cancel = -1;
    int row = m->row;
    switch (mode) {
    case 0:
    case 13:
        func_ov002_022a04b0(m, row + 4);
        func_ov002_0229f088(m->buttons, 14, row, 0, 0xa040, 1);
        m->options = 1;
        m->selection = 0;
        break;
    case 1:
    case 2:
    case 8:
    case 7: {
        int label = mode == 7 ? 6 : mode == 8 ? 7 : mode + 1;
        func_ov002_022a04b0(m, row + 4 + (mode == 7));
        func_ov002_0229f088(m->buttons, 10, row, label, 0xa040, mode != 7);
        func_ov002_0229f088(m->buttons + 1, 18, row,
                            mode == 7   ? 6
                            : mode == 8 ? 8
                                        : label + 2,
                            0xac40, mode == 7);
        m->options = 2;
        m->selection = 0;
        if (mode <= 2)
            m->cancel = 1;
        if (mode == 7) {
            if ((u16)bits >= 256)
                abort();
            m->choice = duel->records[(u16)bits].id;
        }
        break;
    }
    case 4:
        func_ov002_022a04b0(m, row + 5);
        func_ov002_022a0654(m);
        for (int i = 0; i < 7; i++)
            if (bits & (1u << i)) {
                if (m->options >= 3)
                    abort();
                func_ov002_0229f088(m->buttons + m->options, 4 + i * 4, row, 15, 0, i);
                if ((unsigned)i == duel->phase)
                    m->selection = m->cancel = m->options;
                m->options++;
            }
        break;
    case 12: {
        BackgroundLoad b;
        GraphicsLoad_Init(&b);
        b.file = File_Load(data_ov002_022cbc20, 4, 0);
        b.map = -1;
        b.tileOffset = 0xa040;
        b.layer = 7;
        b.paletteOffset = 0x400;
        b.useExtendedPalette = 1;
        b.extendedSlot = 7;
        GraphicsLoad_Run(&b);
        Task_Invoke(b.file);
        func_ov002_022a04b0(m, row + 4);
        break;
    }
    case 32:
        func_ov002_022a04b0(m, row + 1);
        break;
    case 5:
    case 6: {
        int dy = mode == 5 ? 6 : 4;
        m->count = mode == 5 ? 20 : 6;
        func_ov002_022a04b0(m, row + dy + 4);
        if (mode == 5)
            func_ov002_022a07f4(m);
        else
            func_ov002_022a096c(m);
        func_ov002_022a10fc(m, 0);
        arrows(m, row + dy, mode == 5 ? 0xac40 : 0xa040);
        break;
    }
    case 9:
    case 10:
        if (mode == 9)
            m->count = 6;
        else
            m->index = (bits >> 16) & 15;
        func_ov002_022a04b0(m, row + 7);
        if (mode == 9)
            func_ov002_022a0ac4(m);
        else
            func_ov002_022a10fc(m, m->index);
        arrows(m, row + 3, 0xa040);
        break;
    case 3: {
        m->count = func_ov002_021afbc4();
        int lines = func_ov002_022a0c1c(m);
        func_ov002_022a04b0(m, row + 8 + lines);
        func_ov002_022a0d10(m, lines);
        func_ov002_022a10fc(m, 0);
        arrows(m, row + 4 + lines, 0xa040);
        break;
    }
    case 11:
        result(m);
        if (!m->active)
            return;
        break;
    }
    if (!func_ov002_022a1870(m))
        return;
    func_ov002_022ae9c0(&data_ov002_022d1a9c, 1);
    data_ov002_022d0f2c.state = 2;
}

/* 0229f788. Switching the 3D card view is conditional on the board,
 * independently of whether this menu owns the input timer. */
void pc_close_menu(PcMenu *m, void (*switch_focus)(int)) {
    m->closing = 1;
    if (func_ov002_022a1870(m) && data_ov002_022d0f2c.busy < 16)
        data_ov002_022d0f2c.busy = 16;
    if (data_ov002_022d0f2c.focus)
        switch_focus(0);
    func_ov002_022ae9c0(&data_ov002_022d1a9c, 0);
}

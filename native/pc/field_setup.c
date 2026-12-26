#include "field_setup.h"
#include "graphics.h"
#include "card_text.h"
#include "duel_setup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned char host_io[8192], host_palette[2048];
extern char data_ov002_022cba18[], data_ov002_022cba2c[], data_ov002_022cba40[];
extern char data_ov002_022cbe40[], data_ov002_022cbe58[];
extern char data_ov002_022cc218[], data_ov002_022cc230[], data_ov002_022cc248[], data_ov002_022cc264[],
    data_ov002_022cc280[], data_ov002_022cc29c[], data_ov002_022cc2b0[], data_ov002_022cc2c8[];
extern char data_ov002_022cc418[], data_ov002_022cc434[], data_ov002_022cc44c[], data_ov002_022cc464[],
    data_ov002_022cc47c[];
extern char data_ov002_022cc724[], data_ov002_022cc6e4[], data_ov002_022cc714[], data_ov002_022cc72c[],
    data_ov002_022cc71c[];
extern char data_ov002_022cc734[], data_ov002_022cc74c[], data_ov002_022cc764[], data_ov002_022cc77c[],
    data_ov002_022cc794[], data_ov002_022cc7b0[];
extern void func_ov002_0229e128(int *, int);
extern void func_ov002_0229e5a0(void *, int, int);
extern int func_ov002_0229d01c(void *, int, int);
int func_ov002_0229d09c(void *table, void *hud, int right, int left) {
    (void)hud;
    (void)right;
    (void)left;
    return func_ov002_0229d01c(table, 0, 0);
}
static void background(void *file, int layer, int tile, int palette, int slot) {
    BackgroundLoad load;
    GraphicsLoad_Init(&load);
    load.file = file;
    load.map = -1;
    load.layer = layer;
    load.tileOffset = tile;
    load.useExtendedPalette = 1;
    load.extendedSlot = slot;
    load.paletteOffset = palette;
    GraphicsLoad_Run(&load);
}
void func_ov002_022a37c4(PcFieldSequence *s) {
    s->state = s->index = s->step = 0;
    void *task = File_Load(data_ov002_022cbe40, 4, 0);
    background(task, 7, -1, 512, 2);
    background(task, 8, -1, 512, 3);
    Task_Invoke(task);
    task = File_Load(data_ov002_022cbe58, 4, 0);
    background(task, 9, -1, 0xe00, 0);
    Task_Invoke(task);
}
void func_ov002_0229e4e8(void) {
    pc_upload_field_sprite(data_ov002_022cba2c, 0x800, 0x40, 0);
    pc_upload_field_sprite(data_ov002_022cba40, 0x3600, 0xa0, 0);
}
void func_ov002_0229d820(void) { pc_upload_field_sprite(data_ov002_022cba18, 0x400, 0x200, 1); }
void func_ov002_022a5d28(PcFieldMenu *s) {
    s->timer = 0;
    s->angle = 0;
    s->marks.count = s->marks.active = s->marks.timer = 0;
    s->chainCount = s->chainTimer = 0;
    s->cursor = (s->cursor & 0x8000) | 22 | (data_ov002_022cd73c.local & 1);
    pc_upload_field_sprite(data_ov002_022cc218, 0, 0, 0);
    pc_upload_field_sprite(data_ov002_022cc230, 0x9480, 0x200, 1);
    pc_upload_field_sprite(data_ov002_022cc248, 0xa080, -1, 1);
    pc_upload_field_sprite(data_ov002_022cc264, 0xa480, -1, 1);
    pc_upload_field_sprite(data_ov002_022cc280, 0xb280, -1, 1);
    pc_upload_field_sprite(data_ov002_022cc29c, 0x3400, 0x80, 0);
    pc_upload_field_sprite(data_ov002_022cc2b0, 0x8980, 0x1a0, 0);
    pc_upload_field_sprite(data_ov002_022cc2c8, -1, 0x1c0, 0);
    func_ov002_0229e4e8();
    func_ov002_0229d820();
    for (int side = 0; side < 2; side++) {
        for (int j = 0; j < 4; j++)
            func_ov002_0229e5a0(&s->piles[side][j], side, j + 12);
        func_ov002_0229e128((int *)(void *)&s->hands[side], side);
    }
}
void func_ov002_022affe4(int *s) {
    s[1] = 7;
    pc_upload_field_sprite(data_ov002_022cc7b0, 0x1400, 0x200, 1);
}
void func_ov002_022aacc0(void *unused) {
    (void)unused;
    unsigned short control;
    memset(host_io + 0x1010, 0, 4);
    memcpy(&control, host_io + 0x1008, 2);
    control = (control & 0x40) | 0x1c83;
    memcpy(host_io + 0x1008, &control, 2);
    const char *files[] = {data_ov002_022cc418, data_ov002_022cc434, data_ov002_022cc44c,
                           data_ov002_022cc464, data_ov002_022cc47c};
    const int dest[] = {-1, 0x2440, -1, -1, 0x2240};
    for (int i = 0; i < 5; i++) {
        void *task = File_Load(files[i], 4, 0);
        background(task, 5, dest[i], i << 9, 0);
        Task_Invoke(task);
    }
}
void func_ov002_022ae7b4(int *s) {
    /* EUR pointer tables at 022ca4d0 and 022ca4c8 in relocation order. */
    static const char *const labels[] = {data_ov002_022cc724, data_ov002_022cc6e4, data_ov002_022cc714,
                                         data_ov002_022cc72c, data_ov002_022cc71c};
    static const char *const palettes[] = {data_ov002_022cc734, data_ov002_022cc74c};
    s[11] = -1;
    for (int i = 0; i < 3; i++)
        s[1 + i] = s[7 + i] = -1;
    pc_upload_field_sprite(data_ov002_022cc77c, 0x5880, 0x20, 0);
    pc_upload_field_sprite(data_ov002_022cc794, 0x3b00, 0xc0, 0);
    for (int j = 0; j < 5; j++) {
        char path[96];
        int n = snprintf(path, sizeof path, data_ov002_022cc764, labels[j]);
        if (n < 0 || (size_t)n >= sizeof path)
            abort();
        pc_upload_field_sprite(path, 0x5f80 + j * 0x800, -1, 0);
    }
    memcpy(host_palette + 0x6e0, pc_text_palette(), 32);
    for (int j = 0; j < 2; j++)
        pc_upload_field_sprite(palettes[j], -1, (j + 2) << 9, 1);
}

#include <nitro/gx_load.h>
extern char data_ov002_022cbae4[], data_ov002_022cbb00[], data_ov002_022cbb38[], data_ov002_022cbacc[],
    data_ov002_022cbb1c[], data_ov002_022cbb70[], data_ov002_022cbb8c[];
void func_ov002_0229f57c(PcMenu *menu) {
    /* 022cbab4 uses the same file for slots three and four. */
    static const char *const files[] = {data_ov002_022cbae4, data_ov002_022cbb00, data_ov002_022cbb00,
                                        data_ov002_022cbb38, data_ov002_022cbacc, data_ov002_022cbb1c};
    menu->active = 0;
    menu->entries = NULL;
    menu->ids = NULL;
    menu->options = 0;
    for (int j = 0; j < 3; j++) {
        menu->buttons[j].f0 = 0;
        menu->buttons[j].state = 0;
    }
    for (int i = 0; i < 6; i++) {
        void *file = File_Load(files[i], 4, 0);
        background(file, 8, -1, (i + 2) << 9, 3);
        background(file, 7, -1, (i + 2) << 9, 2);
        Task_Invoke(file);
    }
    pc_upload_field_sprite(data_ov002_022cbb70, -1, 0xa00, 1);
    void *file = File_Load(data_ov002_022cbb8c, 4, 0);
    background(file, 7, -1, 0, 2);
    background(file, 9, -1, 0xc00, 0);
    Task_Invoke(file);
    GXS_LoadBGPltt(pc_text_palette(), 0, 32);
}

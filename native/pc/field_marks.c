/* EUR 022a7e00 through 022a822c and 022a8530. The descriptor has native
 * pointers, the field still stores 16-bit card and position codes. */
#include "field_menu.h"
#include "graphics.h"
extern char data_ov002_022cc2e0[], data_ov002_022cc2f8[], data_ov002_022cc310[], data_ov002_022cc32c[],
    data_ov002_022cc348[], data_ov002_022cc364[];
extern unsigned short data_ov002_022d1a9c[];
extern int func_ov002_022ae718(unsigned short *);
extern void *func_ov002_021afb90(int);
extern int Ov002_GetCardCopyAt(int, int, int);
void pc_upload_field_sprite(const char *path, int tile, int palette, int extended) {
    BackgroundLoad load;
    void *file = File_Load(path, 4, 0);
    GraphicsLoad_Init(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = tile;
    load.useExtendedPalette = extended;
    load.paletteOffset = palette;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}
void func_ov002_022a7e00(PcFieldMarks *s, int a, int b, int c, int flag) {
    int value, i;
    if (!s->count)
        pc_upload_field_sprite(flag ? data_ov002_022cc2e0 : data_ov002_022cc2f8, 0xae80, -1, 1);
    if (flag) {
        s->selected = 0;
        s->count = s->count > c + 1 ? s->count : c + 1;
        s->active = s->count;
        *(unsigned int *)func_ov002_021afb90(c) &= ~0x4000;
        return;
    }
    value = Ov002_GetCardCopyAt(a, b, c);
    for (i = 0; i < s->count; i++) {
        if (value == s->entries[i])
            return;
    }
    s->selected = -1;
    s->entries[s->count++] = value;
    s->active = s->count;
}

void func_ov002_022a7f54(PcFieldMarks *s, int a, int b, int c, int flag) {
    int value;
    int i;
    unsigned short temp;
    if (flag) {
        s->selected = c + 1;
        s->count--;
        s->timer = 32;
        if (s->count == 0)
            s->active = 0;
        *(unsigned int *)func_ov002_021afb90(c) |= 0x4000;
        return;
    }
    value = Ov002_GetCardCopyAt(a, b, c);
    s->selected = -1;
    func_ov002_022a7e00(s, a, b, c, flag);
    for (i = 0; i < s->count; i++) {
        if (value == s->entries[i]) {
            s->count--;
            s->active--;
            s->timer = 32;
            temp = s->entries[i];
            s->entries[i] = s->entries[s->count];
            s->entries[s->count] = temp;
            return;
        }
    }
}
static void upload_chain(PcMarkSound sound) {
    pc_upload_field_sprite(data_ov002_022cc310, 0xb980, -1, 0);
    sound(0x36, -1, 0, 1);
}
void pc_chain_mark_add(PcFieldMenu *self, int side, int kind, int count, PcMarkSound sound) {
    if (count - 1 != self->chainCount)
        return;
    self->chain[self->chainCount++] = (side & 1) | ((kind & 31) << 1);
    self->chainTimer = 16;
    upload_chain(sound);
}
void pc_chain_mark_remove(PcFieldMenu *self, int count, PcMarkSound sound) {
    if (count != self->chainCount)
        return;
    self->chainCount--;
    self->chainTimer = -16;
    upload_chain(sound);
}
void func_ov002_022a822c(char *self) {
    (void)self;
    if (func_ov002_022ae718(data_ov002_022d1a9c))
        pc_upload_field_sprite(data_ov002_022cc32c, 0xb980, -1, 0);
    else
        pc_upload_field_sprite(data_ov002_022cc348, 0xb980, 0x60, 0);
}
void func_ov002_022a8530(char *self) {
    (void)self;
    pc_upload_field_sprite(data_ov002_022cc364, 0xc980, -1, 0);
}

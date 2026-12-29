/* EUR 022a7e00 through 022a822c and 022a8530. The descriptor has native
 * pointers, the field still stores 16-bit card and position codes. */
#include "field_menu.h"
#include "graphics.h"
extern char gOv002_FusionMaterialMarkPath[], gOv002_TributeMarkPath[], gOv002_ChainLinkGraphicsPath[], gOv002_DrawIconPath[],
    gOv002_SelectionCursorPath[], gOv002_OpponentWaitIconPath[];
extern unsigned short gOv002_ActionMenu[];
extern int Ov002_IsKind1SelectionActive(unsigned short *);
extern void *Ov002_GetListCard(int);
extern int Ov002_GetCardCopyAt(int, int, int);
void pc_upload_field_sprite(const char *path, int tile, int palette, int extended) {
    GraphicsLoadRequest load;
    void *file = File_Load(path, 4, 0);
    GraphicsLoad_Init(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = tile;
    load.useExtendedPalette = extended;
    load.paletteOffset = palette;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}
void Ov002_MarkTributeOrFusionMaterial(PcFieldMarks *s, int a, int b, int c, int flag) {
    int value, i;
    if (!s->count)
        pc_upload_field_sprite(flag ? gOv002_FusionMaterialMarkPath : gOv002_TributeMarkPath, 0xae80, -1, 1);
    if (flag) {
        s->selected = 0;
        s->count = s->count > c + 1 ? s->count : c + 1;
        s->active = s->count;
        *(unsigned int *)Ov002_GetListCard(c) &= ~0x4000;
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

void Ov002_ConsumeMaterialMark(PcFieldMarks *s, int a, int b, int c, int flag) {
    int value;
    int i;
    unsigned short temp;
    if (flag) {
        s->selected = c + 1;
        s->count--;
        s->timer = 32;
        if (s->count == 0)
            s->active = 0;
        *(unsigned int *)Ov002_GetListCard(c) |= 0x4000;
        return;
    }
    value = Ov002_GetCardCopyAt(a, b, c);
    s->selected = -1;
    Ov002_MarkTributeOrFusionMaterial(s, a, b, c, flag);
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
    pc_upload_field_sprite(gOv002_ChainLinkGraphicsPath, 0xb980, -1, 0);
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
void Ov002_LoadSelectionCursor(char *self) {
    (void)self;
    if (Ov002_IsKind1SelectionActive(gOv002_ActionMenu))
        pc_upload_field_sprite(gOv002_DrawIconPath, 0xb980, -1, 0);
    else
        pc_upload_field_sprite(gOv002_SelectionCursorPath, 0xb980, 0x60, 0);
}
void Ov002_LoadOpponentWaitIcon(char *self) {
    (void)self;
    pc_upload_field_sprite(gOv002_OpponentWaitIconPath, 0xc980, -1, 0);
}

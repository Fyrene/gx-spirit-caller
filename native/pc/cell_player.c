#include "script_sprite.h"
#include "resources.h"
#include "game/scene2d.h"
#include <nitro/gx_load.h>
#include <stdlib.h>
#include <string.h>

/* Use the actual controller types, not the ARM offset-based CellAnimation
 * getters. Seg and Obj carry native pointers. Frame records stay eight bytes
 * and their element offsets are resolved against the enclosing NANR. */
#include "../../src/main/NNS_G2dTickAnimCtrl.legacy_sp3.c"
extern int NNS_G2dResetAnimCtrlState(void *);
extern int Layer_GetSpriteLayer(int), Layer_GetSpriteMapping(int);
extern unsigned char host_io[8192];

typedef struct PcCell {
    Obj ctrl;
    Seg seq;
    PcSpriteData cells, sequences;
    const u8 *element;
    unsigned type;
    int frames[];
} PcCell;
static unsigned half(const u8 *p) { return p[0] | p[1] << 8; }
static unsigned word(const u8 *p) {
    unsigned x;
    memcpy(&x, p, 4);
    return x;
}
static const u8 *span(PcSpriteData b, size_t offset, size_t length) {
    if (offset > b.bytes || length > b.bytes - offset)
        abort();
    return b.data + offset;
}
unsigned pc_sprite_frame(const PcCell *a) { return (unsigned)(a->ctrl.cur - a->frames) / 2; }
static const u8 *element(PcCell *a, unsigned i) {
    unsigned size = a->type == 0 ? 2 : a->type == 2 ? 8 : 16;
    return span(a->sequences, (size_t)word(a->sequences.data + 12) + (unsigned)a->frames[2 * i], size);
}
static void apply(PcCell *a) { a->element = element(a, pc_sprite_frame(a)); }
static void set_frame(PcCell *a, unsigned frame) {
    if (frame >= a->seq.first)
        return;
    a->ctrl.cur = a->frames + 2 * frame;
    a->ctrl.fc = 0;
    apply(a);
}

static void create_all(PcScriptSprite *o, PcSpriteData cells, PcSpriteData bank) {
    const u8 *header = span(bank, 0, 24);
    unsigned count = half(header);
    if (count > 24 || o->set.count > count)
        abort();
    unsigned cell_count = half(span(cells, 0, 24));
    for (unsigned i = 0; i < count; i++) {
        const u8 *seq = span(bank, (size_t)word(header + 4) + 16 * i, 16);
        unsigned n = half(seq), loop = half(seq + 2), type = word(seq + 4), mode = word(seq + 8);
        if (!n || loop >= n || type < 65536 || type > 65538 || mode < 1 || mode > 4)
            abort();
        const u8 *first = span(bank, (size_t)word(header + 8) + word(seq + 12), 8 * n);
        PcCell *a = Task_PostLocked(sizeof *a + 8 * n, _Alignof(PcCell), 0);
        memset(a, 0, sizeof *a);
        a->cells = cells;
        a->sequences = bank;
        a->type = type & 255;
        a->seq = (Seg){n, loop, (int)type, (int)mode, a->frames};
        memcpy(a->frames, first, 8 * n);
        int duration = 0;
        for (unsigned j = 0; j < n; j++) {
            if (half(element(a, j)) >= cell_count)
                abort();
            if (j >= loop && half(first + 8 * j + 4))
                duration = 1;
        }
        if (!duration)
            abort();
        a->ctrl = (Obj){.active = 1, .len = 4096, .seg = &a->seq};
        NNS_G2dResetAnimCtrlState(&a->ctrl);
        apply(a);
        o->animations[i] = a;
    }
}

static void load_set(PcScriptSprite *o) {
    PcObjSet *s = &o->set;
    if (s->cells && s->animations) {
        PcSpriteData cells = pc_sprite_cells(s->cells), bank = pc_sprite_sequences(s->animations);
        o->files[0] = cells.file;
        o->files[1] = bank.file;
        create_all(o, cells, bank);
    }
    if (s->flags & 2)
        return;
    if (s->picture) {
        PcSpriteData image = pc_sprite_picture(s->picture);
        if (o->screen)
            GXS_LoadOBJ(image.data, s->tile, image.bytes);
        else
            GX_LoadOBJ(image.data, s->tile, image.bytes);
        Task_InvokeLocked(image.file);
    }
    if (s->colors) {
        PcSpriteData palette = pc_sprite_colors(s->colors);
        unsigned size = s->mode == 1 ? 512 : 32;
        if (size > palette.bytes)
            abort();
        func_02029c80(o, palette.data, s->palette, size);
        Task_InvokeLocked(palette.file);
    }
}
int func_020296cc(PcScriptSprite *o, const PcObjSet *input, int index) {
    if (input->count > 24)
        abort();
    *o = (PcScriptSprite){.state = o->state,
                          .screen = o->screen,
                          .set = *input,
                          .position = input->position,
                          .active = 1,
                          .visible = 1,
                          .motion.id = -1};
    host_io[(o->screen ? 4096 : 0) + 1] |= 16;
    if (index >= 0) {
        PcScriptSprite *other = Script_FindObject(Script_GetCurrent(), 5, index);
        if (!other || !other->animations[0])
            abort();
        PcCell *source = other->animations[0];
        for (int i = 0; i < 2; i++) {
            o->files[i] = other->files[i];
            duel_retain(o->files[i]);
        }
        create_all(o, source->cells, source->sequences);
    } else
        load_set(o);
    return func_02029c30(o, -1, 1);
}
int func_02029c30(PcScriptSprite *o, int index, int on) {
    if (index < 0)
        o->mask = on ? ~0u : 0;
    else if (index >= 32)
        abort();
    else if (on)
        o->mask |= 1u << index;
    else
        o->mask &= ~(1u << index);
    return 1;
}
int func_02029b6c(PcScriptSprite *o, int pause, int repeat, int index, int frame) {
    int first = index < 0 ? 0 : index, end = index < 0 ? o->set.count : index + 1;
    if (end > 24)
        abort();
    for (int i = first; i < end; i++) {
        PcCell *a = o->animations[i];
        if (!a)
            abort();
        set_frame(a, (u16)frame);
        a->ctrl.active = 1;
        o->paused[i] = pause;
        o->repeat[i] = repeat;
    }
    return 1;
}
int func_020299c4(PcScriptSprite *o) {
    for (unsigned i = 0; i < o->set.count; i++) {
        PcCell *a = o->animations[i];
        if (!(o->mask & (1u << i)) || !a || o->paused[i])
            continue;
        if (NNS_G2dTickAnimCtrl(&a->ctrl, 4096))
            apply(a);
        if (!a->ctrl.active) {
            if (o->repeat[i] & 1) {
                set_frame(a, 0);
                a->ctrl.active = 1;
            } else
                set_frame(a, a->seq.first - 1);
        }
    }
    return 1;
}

/* SpriteList_AddAnimation with the non-affine arguments supplied by
 * 02029a88. The vertical test uses the original signed cell offset before
 * element translation. A cell contributes at most 32 parts in reverse. */
static void add_cell(PcScriptSprite *o, const PcCell *a) {
    PcSpriteData cells = a->cells;
    unsigned stride = half(cells.data + 2) & 1 ? 16 : 8;
    unsigned n = half(cells.data);
    size_t records = word(cells.data + 4);
    const u8 *entry = span(cells, records + stride * half(a->element), stride);
    unsigned count = half(entry);
    const u8 *parts = span(cells, records + n * stride + word(entry + 4), count * 6);
    if (count > 32)
        count = 32;
    int dx = 0, dy = 0;
    if (a->type) {
        int k = a->type == 2 ? 4 : 12;
        dx = (short)half(a->element + k);
        dy = (short)half(a->element + k + 2);
    }
    int engine = o->screen ? 2 : 1;
    unsigned shift = Layer_GetSpriteMapping(Layer_GetSpriteLayer(engine)) + 5;
    unsigned tile = o->set.tile >> shift;
    unsigned palette = o->set.palette >> (o->set.palette >= 512 ? 9 : 5);
    while (count) {
        const u8 *part = parts + 6 * --count;
        int y = (o->position.y >> 4) + (signed char)part[0];
        if (y <= -64 || y >= 192)
            continue;
        int x = (o->position.x >> 4) + half(part + 2);
        Sprite *s = SpriteList_Add(engine, o->slot);
        if (!s)
            abort();
        s->attr01 = (word(part) & 0xfe00e300u) | ((y + dy) & 255) | ((unsigned)((x + dx) & 511) << 16) |
                    ((unsigned)o->blend << 10);
        unsigned attr = half(part + 4);
        s->attr2 = ((attr + tile) & 1023) | ((o->priority & 3) << 10) |
                   ((((attr >> 12) + palette) & 15) << 12);
    }
}
int func_02029a88(PcScriptSprite *o) {
    for (unsigned i = 0; i < o->set.count; i++)
        if ((o->mask & (1u << i)) && o->animations[i])
            add_cell(o, o->animations[i]);
    return 1;
}

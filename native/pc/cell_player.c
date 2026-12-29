#include "script_sprite.h"
#include "cell_set.h"
#include "cell_oam.h"
#include "resources.h"
#include "game/scene2d.h"
#include <nitro/gx_load.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* EUR NNS_G2dInitAnimCtrl and its zeroed callback state. */
void NNS_G2dInitAnimCtrl(AnimationControl *control) {
    *control = (AnimationControl){.active = 1, .speed = 4096};
}

/* Use the actual controller types, not the ARM offset-based CellAnimation
 * getters. Sequence and controller carry native pointers. Frame records stay eight bytes
 * and their element offsets are resolved against the enclosing NANR. */
#include "../../src/main/NNS_G2dTickAnimCtrl.legacy_sp3.c"
_Static_assert(sizeof(G2dAnimFrame) == 8, "NANR frame");
extern int Layer_GetSpriteLayer(int), Layer_GetSpriteMapping(int);
extern unsigned char host_io[8192];

typedef struct PcCell {
    AnimationControl ctrl;
    G2dAnimSequence seq;
    PcSpriteData cells, sequences;
    const u8 *element;
    unsigned type;
    G2dAnimFrame frames[];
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
unsigned pc_sprite_frame(const PcCell *a) { return (unsigned)(a->ctrl.frame - a->frames); }
static const u8 *element(PcCell *a, unsigned i) {
    unsigned size = a->type == 0 ? 2 : a->type == 2 ? 8 : 16;
    return span(a->sequences, (size_t)word(a->sequences.data + 12) + (unsigned)a->frames[i].content, size);
}
static void apply(PcCell *a) { a->element = element(a, pc_sprite_frame(a)); }
static void set_frame(PcCell *a, unsigned frame) {
    if (frame >= a->seq.frameCount)
        return;
    a->ctrl.frame = a->frames + frame;
    a->ctrl.time = 0;
    apply(a);
}

static PcCell *create_cell(PcSpriteData cells, PcSpriteData bank, unsigned i) {
    const u8 *header = span(bank, 0, 24);
    if (i >= half(header))
        abort();
    unsigned cell_count = half(span(cells, 0, 24));
    const u8 *seq = span(bank, (size_t)word(header + 4) + 16 * i, 16);
    unsigned n = half(seq), loop = half(seq + 2), type = word(seq + 4), mode = word(seq + 8);
    if (!n || loop >= n || type < 65536 || type > 65538 || mode < 1 || mode > 4)
        abort();
    const u8 *first = span(bank, (size_t)word(header + 8) + word(seq + 12), 8 * n);
    PcCell *a = Memory_AllocForGroup(sizeof *a + 8 * n, _Alignof(PcCell), 0);
    memset(a, 0, sizeof *a);
    a->cells = cells;
    a->sequences = bank;
    a->type = type & 255;
    a->seq = (G2dAnimSequence){n, loop, (int)type, (int)mode, a->frames};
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
    a->ctrl = (AnimationControl){.active = 1, .speed = 4096, .sequence = &a->seq};
    NNS_G2dResetAnimCtrlState(&a->ctrl);
    apply(a);
    return a;
}

/* Only script objects have 24 mask slots. Standalone animation banks
 * use the capacity of the owning scene, including larger PDA sets. */
static void create_all(PcScriptSprite *o, PcSpriteData cells, PcSpriteData bank) {
    unsigned count = half(span(bank, 0, 24));
    if (count > sizeof o->animations / sizeof o->animations[0] || o->set.count > count)
        abort();
    for (unsigned i = 0; i < count; i++)
        o->animations[i] = create_cell(cells, bank, i);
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
        Memory_FreeBlock(image.file);
    }
    if (s->colors) {
        PcSpriteData palette = pc_sprite_colors(s->colors);
        unsigned size = s->mode == 1 ? 512 : 32;
        if (size > palette.bytes)
            abort();
        Script_UploadSpritePalette(o, palette.data, s->palette, size);
        Memory_FreeBlock(palette.file);
    }
}
int Script_LoadAnimatedSprite(PcScriptSprite *o, const PcObjSet *input, int index) {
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
    return Script_SetAnimationMask(o, -1, 1);
}
int Script_SetAnimationMask(PcScriptSprite *o, int index, int on) {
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
int Script_SetCellPlayback(PcScriptSprite *o, int pause, int repeat, int index, int frame) {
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
int Script_TickCellAnimations(PcScriptSprite *o) {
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
                set_frame(a, a->seq.frameCount - 1);
        }
    }
    return 1;
}

/* NCER stores a byte offset from the end of the variable-stride table.
 * Validate the whole table before resolving a single entry. */
int pc_cell_parts(PcSpriteData cells, unsigned index, PcCellParts *out) {
    if (!cells.data || cells.bytes < 8 || !out)
        return 0;
    unsigned stride = half(cells.data + 2) & 1 ? 16 : 8;
    unsigned n = half(cells.data);
    size_t records = word(cells.data + 4);
    if (index >= n || records < 8 || records > cells.bytes ||
        n > (cells.bytes - records) / stride)
        return 0;
    const u8 *entry = cells.data + records + stride * index;
    size_t start = records + n * stride;
    unsigned offset = word(entry + 4), count = half(entry);
    if (offset > cells.bytes - start || count > (cells.bytes - start - offset) / 6)
        return 0;
    *out = (PcCellParts){cells.data + start + offset, count};
    return 1;
}

/* EUR 0207f934 rounds signed 20.12 offsets toward the next pixel at a tie.
 * Widen before adding the bias. Keep the sign for vertical clipping. */
static int cell_pixel(int coordinate) {
    return (int)(((int64_t)coordinate + 2048) >> 12);
}

/* Translation commutes with wrapping to the 9/8-bit hardware coordinates. */
unsigned pc_cell_oams(Sprite *out, unsigned capacity, PcCellParts cell, int x, int y) {
    unsigned count = cell.count < capacity ? cell.count : capacity;
    unsigned dx = (unsigned)cell_pixel(x);
    unsigned dy = (unsigned)cell_pixel(y);
    for (unsigned i = 0; i < count; ++i) {
        const u8 *part = cell.data + 6 * i;
        unsigned attr = word(part);
        out[i].attr01 = (attr & 0xfe00ff00u) | ((attr + dy) & 255) |
                        ((((attr >> 16) + dx) & 511) << 16);
        out[i].attr2 = half(part + 4);
    }
    return count;
}

/* NANR elements carry either an index alone, full SRT or translation
 * only. Both manual OAM callers and SpriteList need the signed offsets. */
static short cell_offset(const PcCell *a, unsigned axis) {
    if (!a->type) return 0;
    unsigned start = a->type == 2 ? 4 : 12;
    return (short)half(a->element + start + 2 * axis);
}

/* SpriteList_AddAnimation with the non-affine arguments supplied by
 * 02029a88. The vertical test uses the original signed cell offset before
 * element translation. A cell contributes at most 32 parts in reverse. */
static Sprite *add_cell(PcScriptSprite *o, const PcCell *a, unsigned index, int translate,
                     int origin_x, int origin_y) {
    PcCellParts cell;
    if (!pc_cell_parts(a->cells, index, &cell))
        abort();
    Sprite parts[32];
    unsigned count = pc_cell_oams(parts, 32, cell, 0, 0);
    int dx = translate ? cell_offset(a, 0) : 0;
    int dy = translate ? cell_offset(a, 1) : 0;
    int engine = o->screen ? 2 : 1;
    unsigned shift = Layer_GetSpriteMapping(Layer_GetSpriteLayer(engine)) + 5;
    unsigned tile = o->set.tile >> shift;
    unsigned palette = o->set.palette >> (o->set.palette >= 512 ? 9 : 5);
    Sprite *last = NULL;
    while (count) {
        const Sprite *part = &parts[--count];
        int y = origin_y + (signed char)part->attr01;
        if (translate && (y <= -64 || y >= 192))
            continue;
        int x = origin_x + (int)(part->attr01 >> 16);
        Sprite *s = SpriteList_Add(engine, o->slot);
        if (!s)
            abort();
        last = s;
        s->attr01 = (part->attr01 & 0xfe00e300u) | ((y + dy) & 255) | ((unsigned)((x + dx) & 511) << 16) |
                    ((unsigned)o->blend << 10);
        unsigned attr = part->attr2;
        s->attr2 = ((attr + tile) & 1023) | ((o->priority & 3) << 10) |
                   ((((attr >> 12) + palette) & 15) << 12);
    }
    return last;
}
int Script_AddAnimatedSprites(PcScriptSprite *o) {
    for (unsigned i = 0; i < o->set.count; i++)
        if ((o->mask & (1u << i)) && o->animations[i])
            add_cell(o, o->animations[i], half(o->animations[i]->element), 1,
                     o->position.x >> 4, o->position.y >> 4);
    return 1;
}

/* The public animation is the first member. The SDK controller and its
 * relocated sequence remain owned by the same reader as script sprites.
 * A cell index never holds an address. */
typedef struct {
    CellAnimation view;
    PcCell *player;
} SceneCell;
struct AnimationBank {
    unsigned count;
    SceneCell sprites[];
};
int pc_bank_cell(const AnimationBank *bank, unsigned index, PcCellParts *parts) {
    return bank && bank->count && pc_cell_parts(bank->sprites[0].player->cells, index, parts);
}
static void publish_cell(SceneCell *cell) {
    PcCell *a = cell->player;
    cell->view.cell = half(a->element);
    cell->view.x = cell_offset(a, 0);
    cell->view.y = cell_offset(a, 1);
    cell->view.cellBank = (void *)a->cells.data;
    cell->view.control = (AnimationControl){.frame = a->ctrl.frame, .backwards = a->ctrl.backwards,
        .active = a->ctrl.active, .time = a->ctrl.time, .speed = a->ctrl.speed,
        .mode = a->ctrl.mode, .sequence = a->ctrl.sequence};
}

void pc_load_cell_set(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
                      size_t capacity, int picture, int palette, int engine,
                      const SpriteFiles *files, int extended, int palette_size, void **loaded) {
    if ((engine != ENGINE_MAIN && engine != ENGINE_SUB) || !files->ncer || !files->nanr ||
        picture < 0 || palette < 0 || palette_size < 0)
        abort();
    PcScriptSprite o = {.screen = engine == ENGINE_SUB};
    PcSpriteData cell_data = pc_sprite_cells(files->ncer);
    PcSpriteData sequences = pc_sprite_sequences(files->nanr);
    unsigned count = half(span(sequences, 0, 24));
    if (!count || count > capacity)
        abort();
    AnimationBank *bank = Memory_AllocForGroup(sizeof *bank + count * sizeof(SceneCell), _Alignof(AnimationBank), 0);
    bank->count = count;
    for (unsigned i = 0; i < count; ++i) {
        SceneCell *cell = &bank->sprites[i];
        *cell = (SceneCell){.player = create_cell(cell_data, sequences, i)};
        publish_cell(cell);
        sprites[i] = &cell->view;
    }
    *animations = bank;
    *cells = sprites[0]->cellBank;
    loaded[0] = cell_data.file;
    loaded[1] = sequences.file;
    /* SpriteSet_Load uses NNS_G2dLoadImage1DMapping. Unlike script
     * GX_LoadOBJ transfers this also sets the engine's DISPCNT mapping. */
    if (files->ncgr)
        pc_load_obj_image(files->ncgr, engine, picture);
    o.set.flags = extended != 0;
    if (files->nclr && palette_size) {
        PcSpriteData colors = pc_sprite_colors(files->nclr);
        if ((unsigned)palette_size > colors.bytes)
            abort();
        Script_UploadSpritePalette(&o, colors.data, palette, palette_size);
        Memory_FreeBlock(colors.file);
    }
}

/* Overlays 5 and 14 pass one animation destination. An NCER may
 * have many cells, but these NANRs must have only one sequence. */
void SpriteSet_Load(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
                    int picture, int palette, int engine, const SpriteFiles *files, int extended,
                    int size, void **loaded) {
    pc_load_cell_set(animations, cells, sprites, 1, picture, palette, engine, files,
                     extended, size > 0 ? size : 0, loaded);
}

/* Hair and face retain the file until VBlank. Both refer to its
 * palette at byte 40, so reject other NCLR layouts here. */
void *SpriteFile_LoadPalette(void **colours, char *path) {
    PcSpriteData p = pc_sprite_colors(path);
    if (p.data != (unsigned char *)p.file + 40 || p.bytes < EXTENDED_PALETTE_SIZE)
        abort();
    *colours = (unsigned char *)p.file + 24;
    return p.file;
}
void SpriteSet_Free(AnimationBank *bank, CellAnimation **sprites, void **loaded) {
    for (unsigned i = 0; i < bank->count; ++i) {
        if (sprites[i] != &bank->sprites[i].view)
            abort();
        Memory_FreeBlock(bank->sprites[i].player);
        sprites[i] = NULL;
    }
    Memory_FreeBlock(bank);
    for (int i = 0; i < 2; ++i) {
        Memory_FreeBlock(loaded[i]);
        loaded[i] = NULL;
    }
}
void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame) {
    SceneCell *cell = (SceneCell *)sprite;
    set_frame(cell->player, frame);
    publish_cell(cell);
}
void CellAnimation_SetActive(CellAnimation *sprite, int active) {
    SceneCell *cell = (SceneCell *)sprite;
    cell->player->ctrl.active = active;
    publish_cell(cell);
}
int CellAnimation_IsPlaying(CellAnimation *sprite) { return sprite->control.active; }
int CellAnimation_GetFrame(CellAnimation *sprite) {
    return pc_sprite_frame(((SceneCell *)sprite)->player);
}
u16 CellAnimation_GetFrameCount(CellAnimation *sprite) {
    return ((SceneCell *)sprite)->player->seq.frameCount;
}
void G2d_RestartCellAnimation(CellAnimation *sprite) {
    SceneCell *cell = (SceneCell *)sprite;
    NNS_G2dResetAnimCtrlState(&cell->player->ctrl);
    cell->player->ctrl.active = 1;
    apply(cell->player);
    publish_cell(cell);
}
void NNS_G2dTickCellAnimation(CellAnimation *sprite, int time) {
    SceneCell *cell = (SceneCell *)sprite;
    if (NNS_G2dTickAnimCtrl(&cell->player->ctrl, time))
        apply(cell->player);
    publish_cell(cell);
}
void pc_submit_cell(int engine, CellAnimation *sprite, unsigned offset, const int position[2],
                    int order, int priority, unsigned picture, unsigned palette) {
    pc_submit_cell_mode(engine, sprite, offset, position, order, priority, picture, palette, 0);
}
void pc_submit_cell_mode(int engine, CellAnimation *sprite, unsigned offset, const int position[2],
                         int order, int priority, unsigned picture, unsigned palette, int mode) {
    if ((unsigned)mode > 1)
        abort();
    SceneCell *cell = (SceneCell *)sprite;
    if ((engine != ENGINE_SUB && engine != ENGINE_MAIN) || offset > 65535)
        abort();
    PcScriptSprite o = {.screen = engine == ENGINE_SUB, .slot = order, .priority = priority,
                        .blend = mode, .set = {.tile = picture, .palette = palette}};
    add_cell(&o, cell->player, sprite->cell + offset, 0,
             cell_pixel(position[0]), cell_pixel(position[1]));
}

/* Untransformed scene animations share the same cell reader and reverse
 * submission as script sprites. Reject unsupported affine/OBJ modes. */
Sprite *SpriteList_AddAnimation(int engine, CellAnimation *sprite, int *position, u16 affine,
        int doubleSize, void *matrix, int order, int priority, int picture, int palette,
        int mode, int mosaic) {
    (void)affine;
    if (!sprite || !position || (engine != ENGINE_MAIN && engine != ENGINE_SUB) ||
        matrix || doubleSize || (unsigned)mode > 1 || mosaic || picture < 0 || palette < 0) {
        fputs("Unsupported SpriteList_AddAnimation arguments\n", stderr);
        abort();
    }
    PcScriptSprite o = {.screen = engine == ENGINE_SUB, .slot = order, .priority = priority,
                        .blend = mode, .set = {.tile = picture, .palette = palette}};
    SceneCell *cell = (SceneCell *)sprite;
    return add_cell(&o, cell->player, sprite->cell, 1,
                    cell_pixel(position[0]), cell_pixel(position[1]));
}

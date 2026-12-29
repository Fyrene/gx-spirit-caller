#include "script_bg.h"
#include "resources.h"
#include <stdlib.h>
#include <string.h>
extern unsigned char host_io[];
extern unsigned Vram_GetBgExtPaletteBanks(void);

int Script_QueueBackgroundLoad(PcScriptBg *o) {
    if (!o->input.name)
        return 1;
    Request r = {.type = 1,
                 .a = o->target.a,
                 .b = o->target.b,
                 .sub = &o->target,
                 .callback = Script_FinishBackgroundLoad,
                 .arg = o};
    size_t n = strlen(o->input.name);
    if (n >= sizeof r.name)
        abort();
    memcpy(r.name, o->input.name, n + 1);
    if (r.a >= 0 || r.b >= 0) {
        LoadQueue_AddOrReplace(&r);
        o->busy = 1;
    }
    return 1;
}

/* 020278dc keeps the entire script cursor and the assigned BG number.
 * The graphics request refers to a live target until its callback. */
int Script_ResetBackground(PcScriptBg *o, const PcBgInput *r) {
    int layer = o->layer;
    *o = (PcScriptBg){.state = o->state,
                      .input = *r,
                      .position = r->position,
                      .layer = layer,
                      .active = 1,
                      .visible = 1,
                      .loaded = 1,
                      .motion.id = -1};
    unsigned bank = (r->flags & 2) ? r->offset >> 14 : 0;
    if ((unsigned)layer < 8) {
        unsigned local = layer % 4;
        unsigned upper = layer >= 4 || Vram_GetBgExtPaletteBanks() != 32;
        unsigned char *reg = host_io + 8 + 4096 * (layer / 4) + 2 * local;
        unsigned short ctrl;
        memcpy(&ctrl, reg, 2);
        ctrl = (ctrl & 0x43) | (r->size << 14) | (r->colors << 7) | (local << 9) | ((bank + 1) << 2);
        if (local < 2 && upper)
            ctrl |= 0x2000;
        memcpy(reg, &ctrl, 2);
        o->target.mode = layer + (layer >= 4);
        o->target.palette_slot = local < 2 && upper ? local + 2 : local;
    }
    Script_SetBackgroundPriority(o);
    Script_UpdateBackgroundPlanes(o);
    o->target.x = (o->position.x >> 4) & 127;
    o->target.y = (o->position.y >> 4) & 127;
    o->target.a = (r->flags & 4) ? -1 : (int)(r->offset - (bank << 14));
    o->target.b = (r->flags & 8) ? -1 : (short)r->palette;
    o->target.flag = r->flags & 1;
    return Script_QueueBackgroundLoad(o);
}
int Script_SetBackgroundPaletteTransition(PcScriptBg *o, int value, int duration) {
    o->animate = 0;
    if (duration < 0) {
        if (o->palette)
            Memory_FreeBlock(o->palette);
        o->palette = NULL;
        return 1;
    }
    if (!o->palette && o->loaded) {
        unsigned size = o->input.colors == 1 ? 512 : 32;
        o->palette = Memory_AllocForGroup(size, 4, 0);
        unsigned char *data = duel_file_load(o->input.name, 4, 0);
        pc_read_palette(o->palette, size, data);
        Memory_FreeBlock(data);
    }
    o->value = value;
    o->duration = duration;
    o->counter = 0;
    o->animate = duration != 0;
    if (!duration && o->palette) {
        Query q = {0, o, 2};
        LoadQueue_CancelParts(&q);
        o->duration = 2;
        o->counter = 1;
        Script_StepBackgroundPalette(o);
        o->duration = o->counter = 0;
    }
    return 1;
}

/* PALT belongs to both background and single-sprite files. */
void pc_read_palette(unsigned short *dst, unsigned size, const unsigned char *data) {
    size_t bytes = duel_block_length(data);
    unsigned n = 0;
    if (bytes < 16)
        abort();
    unsigned count = data[14] | data[15] << 8;
    size_t at = data[12] | data[13] << 8;
    for (unsigned i = 0; i < count; i++) {
        if (at > bytes || bytes - at < 8)
            abort();
        unsigned length;
        memcpy(&length, data + at + 4, 4);
        if (length < 8 || length > bytes - at)
            abort();
        if (!memcmp(data + at, "PALT", 4)) {
            if (length < 12 || (size != 32 && size != 512) || size > bytes - at - 12)
                abort();
            memcpy(&n, data + at + 8, 4);
            if (!n || n > (length - 12) / 2)
                abort();
            /* The fade routines copy a full 16/256-colour bank from the
             * palette pointer. Some EUR sprites supply only 128 colours.
             * Preserve the following file bytes just as Copy32 does,
             * but only when the complete transfer lies in the resource. */
            if (n < size / 2) {
                const unsigned char *next = data + at + length;
                size_t left = bytes - at - length;
                unsigned following;
                if (length != 12 + 2*n || i + 1 >= count || left < 8 ||
                    (memcmp(next,"OBJD",4) && memcmp(next,"BGDT",4)))
                    abort();
                memcpy(&following, next+4, 4);
                if (following < size-2*n || following > left) abort();
            }
            memcpy(dst, data + at + 12, size);
            break;
        }
        at += length;
    }
    if (!n)
        abort();
}

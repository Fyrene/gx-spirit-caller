#include "graphics.h"
#include "script_request.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern u8 host_io[8192], host_palette[2048], host_vram[0xa4000];
static size_t host_size(const void *p) { return card_length(p); }
static u16 half(const u8 *p) {
    u16 v;
    memcpy(&v, p, 2);
    return v;
}
static u32 word(const u8 *p) {
    u32 v;
    memcpy(&v, p, 4);
    return v;
}
static int texel(const u8 *tile, int x, int y, int bpp) {
    int pos = y * 8 + x;
    return bpp == 8 ? tile[pos] : (tile[pos / 2] >> ((x & 1) * 4)) & 15;
}
#include "text_bg_upload.h"

/* EUR GraphicsLoad_LoadSprites. All lengths belong to the serialized
 * record. The data pointer and the destination are native addresses. */
static int load_sprites(BackgroundLoad *b, const u8 *p, size_t size, PcSpriteView *view) {
    if (size < 32)
        return 0;
    size_t metadata = word(p + 12), bytes = word(p + 28);
    size_t at = 32 + ((metadata + 3) & ~(size_t)3);
    if (at > size || bytes > size - at)
        return 0;
    if (metadata) {
        if (!p[10] || metadata / p[10] > 65535)
            return 0;
        b->unk12 = (u16)(metadata / p[10]);
        if (view)
            *view = (PcSpriteView){p + 32, metadata / p[10], p[8] & 3, p[9] & 15, half(p + 24) & 127};
    }
    if (b->tileOffset != -1 && bytes) {
        size_t limit = b->layer == 4 ? 0x40000 : 0x20000;
        if ((unsigned)b->tileOffset > limit || bytes > limit - b->tileOffset)
            return 0;
        switch (b->layer) {
        case 4:
            GX_LoadOBJ(p + at, b->tileOffset, bytes);
            break;
        case 9:
            GXS_LoadOBJ(p + at, b->tileOffset, bytes);
            break;
        default:
            return 0;
        }
    }
    return 1;
}

/* Iterate the actual block count. Compact card thumbnails omit PALT
 * and retain the full file length in the header. */
static int load_blocks(BackgroundLoad *b, PcSpriteView *view, int queued) {
    const u8 *file = b->file;
    size_t n = card_length(file);
    if (view)
        *view = (PcSpriteView){0};
    if (n < 16 || b->layer >= 10 || half(file + 12) != 16 || !half(file + 14))
        return 0;
    size_t at = 16;
    for (unsigned i = 0; i < half(file + 14); i++) {
        if (n - at < 8)
            return 0;
        const u8 *p = file + at;
        size_t size = word(p + 4);
        if (size < 8 || size > n - at)
            return 0;
        switch (word(p)) {
        case 0x544c4150:
            if (at != 16 || (b->paletteOffset != -1 && !upload_palette_only(b)))
                return 0;
            break;
        case 0x54444742:
            if (at == 16 || at != 16u + word(file + 20) || size < 28)
                return 0;
            /* GraphicsLoad_LoadBackground checks these destinations independently.
             * PALT was already transferred even if both BGDT destinations are off. */
            if (queued) {
                if (!upload_text_cells(b, NULL, 0, 1))
                    return 0;
            } else if ((b->map != -1 || b->tileOffset != -1) && !upload_text_bg(b))
                return 0;
            break;
        case 0x444a424f:
            if (!load_sprites(b, p, size, view))
                return 0;
            break;
        }
        at += size;
    }
    return 1;
}
int pc_graphics_load(BackgroundLoad *b, PcSpriteView *view) {
    return load_blocks(b, view, 0);
}
static int run_load(BackgroundLoad *load, int queued) {
    if (!load_blocks(load, NULL, queued)) {
        fprintf(stderr, "Unsupported graphics request layer=%u tile=%d palette=%d bytes=%zu\n",
                load->layer, load->tileOffset, load->paletteOffset, card_length(load->file));
        abort();
    }
    return 0;
}

int GraphicsLoad_Run(BackgroundLoad *load) {
    return run_load(load, 0);
}

void pc_upload_request(PcRequestTarget *target, void *file) {
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = file;
    b.tileOffset = target->a;
    b.paletteOffset = target->b;
    b.layer = target->mode;
    b.useExtendedPalette = target->flag;
    b.extendedSlot = target->palette_slot;
    b.x = target->x;
    b.y = target->y;
    run_load(&b, 1);
    target->pad12 = b.unk12;
}

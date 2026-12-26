#include "script_sprite.h"
#include "resources.h"
#include <stdlib.h>
#include <string.h>
#include <nitro/gx_load.h>
#include "game/scene2d.h"
#include "display_regs.h"

static unsigned word(const unsigned char *p) {
    unsigned x;
    memcpy(&x, p, sizeof x);
    return x;
}

/* Nitro graphics blocks use byte offsets from the start of their
 * payload. Keep those offsets out of the native view. */
static PcSpriteData open_block(const char *name, const char *file_tag, const char *tag) {
    unsigned char *p = duel_file_load(name, 4, 0);
    size_t n = duel_block_length(p);
    if (n < 24 || memcmp(p, file_tag, 4) || word(p + 8) != n || !p[14] || p[12] != 16 || p[13] ||
        memcmp(p + 16, tag, 4))
        abort();
    unsigned bytes = word(p + 20);
    if (bytes < 8 || bytes > n - 16)
        abort();
    return (PcSpriteData){p, p + 24, bytes - 8};
}

PcSpriteData pc_sprite_colors(const char *name) {
    PcSpriteData block = open_block(name, "RLCN", "TTLP");
    if (block.bytes < 16)
        abort();
    unsigned offset = word(block.data + 12), bytes = word(block.data + 8);
    if (offset < 16 || offset > block.bytes || bytes > block.bytes - offset)
        abort();
    return (PcSpriteData){block.file, block.data + offset, bytes};
}

static PcSpriteData picture(const char *name, unsigned *layout) {
    PcSpriteData block = open_block(name, "RGCN", "RAHC");
    if (block.bytes < 24)
        abort();
    unsigned offset = word(block.data + 20), bytes = word(block.data + 16);
    if (offset < 24 || offset > block.bytes || bytes > block.bytes - offset)
        abort();
    if (layout)
        *layout = word(block.data + 8);
    return (PcSpriteData){block.file, block.data + offset, bytes};
}
PcSpriteData pc_sprite_picture(const char *name) {
    return picture(name, NULL);
}

/* NNS_G2dLoadImage1DMapping updates only the target engine from the
 * NCGR header. Plain GX_LoadOBJ calls retain the current mapping. */
void pc_load_obj_image(const char *name, int vram, unsigned offset) {
    unsigned mapping;
    PcSpriteData image = picture(name, &mapping);
    if ((mapping & ~SPRITE_MAPPING_MASK) || !(mapping & 16))
        abort();
    if (vram == VRAM_2D_MAIN) {
        REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | mapping;
        GX_LoadOBJ(image.data, offset, image.bytes);
    } else if (vram == VRAM_2D_SUB) {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | mapping;
        GXS_LoadOBJ(image.data, offset, image.bytes);
    } else {
        abort();
    }
    Task_InvokeLocked(image.file);
}
PcSpriteData pc_sprite_cells(const char *name) {
    return open_block(name, "RECN", "KBEC");
}
PcSpriteData pc_sprite_sequences(const char *name) {
    return open_block(name, "RNAN", "KNBA");
}

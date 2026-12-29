#include "script_sprite.h"
#include "resources.h"
#include "game/scene2d.h"
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <stdlib.h>
#include <string.h>

extern char gScriptCardPictureDir[];
int Script_UploadSpritePalette(PcScriptSprite *o, const void *p, unsigned offset, unsigned size) {
    int extended = (o->single ? o->image.flags : o->set.flags) & 1;
    if (!o->screen) {
        if (extended) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(p, offset, size);
            Vram_EndSpritePaletteLoad();
        } else
            GX_LoadOBJPltt(p, offset, size);
    } else {
        if (extended) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(p, offset, size);
            Vram_EndSubSpritePaletteLoad();
        } else
            GXS_LoadOBJPltt(p, offset, size);
    }
    return 1;
}
static unsigned colors(PcScriptSprite *o) {
    return (o->single ? o->image.mode : o->set.mode) == 1 ? 256 : 16;
}
int Script_StepSpritePalette(PcScriptSprite *o) {
    unsigned n = colors(o);
    u16 *out = pc_fade_colors(o->palette, n, o->value, o->duration, o->counter);
    Script_UploadSpritePalette(o, out, o->single ? o->image.palette : o->set.palette, n * 2);
    Memory_FreeBlock(out);
    if (++o->counter >= o->duration)
        o->counter = 0;
    return 1;
}
static void *picture(const char *name) {
    if (!strstr(name, gScriptCardPictureDir))
        return File_Load(name, 4, 0);
    int id = 0;
    for (int i = 8; i < 12; i++) {
        if (name[i] < '0' || name[i] > '9')
            abort();
        id = id * 10 + name[i] - '0';
    }
    return Card_LoadSmallPicture(id);
}

int Script_SetSpritePaletteTransition(PcScriptSprite *o, int value, int duration) {
    o->animate = 0;
    if (duration < 0) {
        if (o->palette)
            Memory_FreeBlock(o->palette);
        o->palette = NULL;
        return 1;
    }
    if (!o->palette) {
        unsigned size = colors(o) * 2;
        o->palette = Memory_AllocForGroup(size, 4, 0);
        if (o->single) {
            void *data = picture(o->image.name);
            pc_read_palette(o->palette, size, data);
            Memory_FreeBlock(data);
        } else {
            PcSpriteData palette = pc_sprite_colors(o->set.colors);
            if (palette.bytes < size)
                abort();
            memcpy(o->palette, palette.data, size);
            Memory_FreeBlock(palette.file);
        }
    }
    o->value = value;
    o->duration = duration;
    o->counter = 0;
    o->animate = duration != 0;
    if (!duration) {
        Query q = {0, o, 2};
        LoadQueue_CancelParts(&q);
        o->duration = 2;
        o->counter = 1;
        Script_StepSpritePalette(o);
        o->duration = o->counter = 0;
    }
    return 1;
}

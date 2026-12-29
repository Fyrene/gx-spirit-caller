#include "script_providers.h"
#include "script_bg.h"
#include "resources.h"
#include "nitro/gx_load.h"
#include <string.h>
#include <stdlib.h>
extern unsigned char host_io[8192];

int Script_UploadBackgroundPalette(PcScriptBg *o, const void *src, unsigned offset, unsigned bytes) {
    int extended = (o->loaded ? o->input.flags : (unsigned)o->input.palette) & 1;
    if (o->loaded && extended)
        offset += o->target.palette_slot * 0x2000;
    if ((unsigned)o->layer >= 8)
        return 1;
    if (o->layer < 4) {
        if (extended) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(src, offset, bytes);
            GX_EndLoadBGExtPltt();
        } else
            GX_LoadBGPltt(src, offset, bytes);
    } else {
        if (extended) {
            Vram_BeginSubBgPaletteLoad();
            GXS_LoadBGExtPltt(src, offset, bytes);
            Vram_EndSubBgPaletteLoad();
        } else
            GXS_LoadBGPltt(src, offset, bytes);
    }
    return 1;
}
unsigned short *pc_fade_colors(const unsigned short *palette, unsigned count, int amount,
                               int duration, int step) {
    unsigned short *out = Memory_AllocForGroup(count * 2, 4, 0);
    int half = duration / 2;
    if (half <= 0)
        abort();
    int phase = step > half ? duration - step : step;
    int white = amount >= 0 ? amount * 31 : 0;
    amount = abs(amount);
    for (unsigned i = 0; i < count; i++) {
        unsigned color = 0;
        for (int shift = 0; shift <= 10; shift += 5) {
            int channel = (palette[i] >> shift) & 31;
            int target = (channel * (16 - amount) + white) / 16;
            int value = (target * phase + channel * (half - phase)) / half;
            color |= (value & 31) << shift;
        }
        out[i] = color;
    }
    return out;
}
int Script_StepBackgroundPalette(PcScriptBg *o) {
    unsigned count = (!o->loaded || o->input.colors == 1) ? 256 : 16;
    unsigned short *out = pc_fade_colors(o->palette, count, o->value, o->duration, o->counter);
    Script_UploadBackgroundPalette(o, out, o->loaded ? o->input.palette : 0, count * 2);
    Memory_FreeBlock(out);
    if (++o->counter >= o->duration)
        o->counter = 0;
    return 1;
}
int Script_DrawBackground(void *arg) {
    PcScriptBg *o = arg;
    if (!o->active)
        return 1;
    if ((unsigned)o->layer < 8) {
        unsigned x = -(o->position.x >> 4) & 511;
        unsigned y = -(o->position.y >> 4) & 511;
        unsigned scroll = x | (y << 16);
        memcpy(host_io + 16 + 4096 * (o->layer / 4) + 4 * (o->layer % 4), &scroll, 4);
    }
    if (o->animate && o->palette)
        Script_StepBackgroundPalette(o);
    return 1;
}

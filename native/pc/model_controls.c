/* Main 0200c65c..0200c824. The command reader resolves matrix references
 * before they enter the per-material table. The script owns the matrices. */
#include "model_instance.h"
#include "resources.h"
#include "object_draw.h"
#include <string.h>

static unsigned bit_change(unsigned prior, int index, int value) {
    unsigned mask = index < 0 ? ~0u : index < 32 ? 1u << index : 0;
    return value ? prior | mask : prior & ~mask;
}
int Object3d_SetNodeVisibilityMask(Context *o, int index, int value) {
    o->a = (int)bit_change(o->a, index, value);
    return 1;
}
int Object3d_SetMaterialEnableMask(Context *o, int index, int value) {
    o->enabled = bit_change(o->enabled, index, value);
    return 1;
}
int Object3d_SetAlphaScaleMask(Context *o, int index, int value) {
    o->scale = bit_change(o->scale, index, value);
    return 1;
}
int Object3d_SetZeroAlphaMask(Context *o, int index, int value) {
    o->hidden = bit_change(o->hidden, index, value);
    return 1;
}
int Object3d_SetMaterialLights(Context *o, int index, unsigned flags) {
    if (index < 0)
        o->poly.ownlights = 0;
    else {
        ModelMaterial *m = o->model.f00;
        if (!m || (size_t)index >= duel_block_length(m) / sizeof *m)
            return 0;
        m[index].light0 = !!(flags & 1);
        m[index].light1 = !!(flags & 2);
        m[index].light2 = !!(flags & 4);
        m[index].light3 = !!(flags & 8);
        o->poly.ownlights = 1;
    }
    return 1;
}
int Object3d_SetTextureMatrixOverride(Context *o, int index, const unsigned *matrix) {
    if ((unsigned)index >= 32)
        return 0;
    if (!o->f280) {
        size_t bytes = 32 * sizeof *o->f280;
        o->f280 = Memory_AllocForGroup(bytes, _Alignof(const unsigned *), 0);
        if (!o->f280)
            return 0;
        memset(o->f280, 0, bytes);
    }
    o->f280[index] = matrix;
    return 1;
}

/* EUR 0200c428. Read from the initial palette on every change so that
 * consecutive fade levels never compound each other's rounding. */
int Object3d_AdjustPaletteBrightness(Context *o, int index, int amount) {
    if (o->parent || index < 0 || index >= o->model.f28 || !o->model.f1c)
        return 0;
    DestEntry_0200b2f4 *entry = (DestEntry_0200b2f4 *)o->model.f1c + index;
    if (!entry->f0 || !entry->f4 || (entry->f4 & 1))
        return 0;
    if (!o->f274) {
        o->f274 = Memory_AllocForGroup(entry->f4, 4, 0);
        if (!o->f274)
            return 0;
        memcpy(o->f274, entry->f0, entry->f4);
        o->reserved278 = index;
    }
    if (o->reserved278 != index)
        return 0;
    if (!amount)
        memcpy(entry->f0, o->f274, entry->f4);
    else {
        int64_t magnitude = amount < 0 ? -(int64_t)amount : amount;
        int64_t scale = 16 - magnitude, bias = amount > 0 ? 31 * magnitude : 0;
        for (unsigned i = 0; i < entry->f4; i += 2) {
            uint16_t color, result = 0;
            memcpy(&color, (char *)o->f274 + i, 2);
            for (int shift = 0; shift <= 10; shift += 5) {
                int channel = (color >> shift) & 31;
                result |= (unsigned)((channel * scale + bias) / 16) << shift;
            }
            memcpy(entry->f0 + i, &result, 2);
        }
    }
    o->armed = 1;
    return 1;
}
int Object3d_DiscardPaletteBackup(Context *o) {
    if (o->f274)
        Memory_FreeBlock(o->f274);
    o->f274 = NULL;
    o->reserved278 = 0;
    o->armed = 0;
    return 1;
}

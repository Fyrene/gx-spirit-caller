#include "script-model.h"

/* A vacant entry before an existing key takes priority in both tables. */
int pc_override_texture(Context *model, int key, int address, const Dst_0200b250 *source)
{
    for (unsigned i = 0; i < 8; ++i) {
        if (model->entries[i].index < 0 || model->entries[i].index == key) {
            model->entries[i].texture = *source;
            model->entries[i].texture.w18 = address;
            model->entries[i].index = key;
            return 1;
        }
    }
    return 0;
}

int pc_override_palette(Context *model, int key, int address)
{
    for (unsigned i = 0; i < 8; ++i) {
        if (model->entries2[i].index < 0 || model->entries2[i].index == key) {
            model->entries2[i].palette.f8 = address;
            model->entries2[i].index = key;
            return 1;
        }
    }
    return 0;
}

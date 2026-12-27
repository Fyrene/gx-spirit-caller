#include "game/ov019_core.h"

typedef struct {
    int y[8];
} FloatOffsets;

/* Adds the portrait, which has three layers, and a spirit that floats up and down beside it. */
int Ov019_AddPortraitSprites(DuelistInfo *info) {
    int position[2];

    if (info->portraitChanged == 0 && info->duelist > 0) {
        position[0] = FX(info->x);
        position[1] = FX(96);
        for (int i = 0; i < 3; ++i)
            pc_submit_cell(ENGINE_MAIN, info->portrait.sprites[i], 0, position, 6 - i, 3,
                           PORTRAIT_PICTURE_OFFSET, EXTENDED_PALETTE_SIZE);
        if (Ov019_HasSpirit(info, Ov019_GetPortrait(info))) {
            FloatOffsets offsets = *(const FloatOffsets *)gOv019_FloatOffsets;
            int lower = 0;

            if (Ov019_GetPortrait(info) == DUELIST_CHAZZ_2) {
                lower = 32;
            }
            position[0] = FX(info->x - 56);
            position[1] = FX(lower + 64 + offsets.y[(gSharedState.frame >> 3) & 7]);
            pc_submit_cell(ENGINE_MAIN, info->spirit.sprites[0], 0, position, 7, 3, 0, 0);
        }
    }
    return 1;
}

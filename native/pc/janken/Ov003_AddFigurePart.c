#include "game/ov003_core.h"
#include "cell_set.h"

/* A spirit floats up and down, beside its duelist or as the opponent itself; Chazz's is lower than
 * the others. The duelist comes from gSharedState_DuelistIds[side], not from SIDE_INDEX(side). */
void Ov003_AddFigurePart(Janken *janken, int side, int part, int animation, int cell, int order,
    int priority) {
    int lower = 0;
    int duelist = gSharedState_DuelistIds[side];
    int picture;                    /* as in Ov003_LoadFigurePart */
    int engine;
    int palette;
    int position[2];
    int *offsets;

    if (duelist == DUELIST_CHAZZ_2) {
        if (gSave.system.chapter >= 23) {
            lower = 32;
        }
    }
    switch (part) {
    default:
    case PART_HAIR:
        picture = 0xc0;
        break;
    case PART_FACE:
        picture = 0x180;
        break;
    case PART_CLOTHES:
        picture = 0x200;
        break;
    case PART_DISK:
        picture = 0x300;
        break;
    case PART_SPIRIT:
        picture = 0x380;
        break;
    }
    palette = part + 1;
    if (side != SIDE_PLAYER) {
        engine = ENGINE_MAIN;
    } else {
        engine = ENGINE_SUB;
    }
    {
        FloatOffsets table = gOv003_FloatOffsets;

        offsets = table.y;
        if (part == PART_SPIRIT) {
            position[0] = (janken->figureX - 56) * 4096;
            position[1] = FX(lower + 64 + offsets[(gSharedState.frame >> 3) & 7]);
        } else {
            int y = 96;

            if (Duelist_IsSpirit(duelist)) {
                y += table.y[(gSharedState.frame >> 3) & 7];
            }
            position[0] = janken->figureX * 4096;
            position[1] = FX(y);
        }
        pc_submit_cell(engine, janken->figures[side].sprites[part][animation], cell, position,
            order, priority, picture << 7, palette * EXTENDED_PALETTE_SIZE);
    }
}

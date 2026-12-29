#include "game/ov000_story.h"
#include "cell_set.h"
#include "script_sprite.h"
#include <stdio.h>
#include <stdlib.h>

/* EUR Ov000_WritePortraitPaths. Only person 55 has language variants. */
void Ov000_WritePortraitPaths(int person, char **paths) {
    const char *suffix = "";
    static const char *const extensions[] = {"LZNCER", "LZNANR", "LZNCGR", "LZNCLR"};
    if ((unsigned)person > LAST_PERSON)
        person = 0;
    if (person == PERSON_BY_LANGUAGE)
        suffix = gSave.language ? "_e" : "_j";
    for (int i = 0; i < 4; ++i) {
        int size = snprintf(paths[i], 64, "/Bustup/bu%03d%s.%s", person, suffix, extensions[i]);
        if (size < 0 || size >= 64)
            abort();
    }
}

void Ov000_LoadPortraitFiles(Portrait *p, char **paths, int size) {
    if (p->loaded[0])
        Ov000_FreePortrait(p);
    SpriteFiles files = {paths[0], paths[1], paths[2], p->separateColours ? NULL : paths[3]};
    p->paletteSize = size;
    Sprite_DoNothing();
    pc_load_cell_set(&p->animations, &p->cells, p->sprites, EXPRESSIONS * PARTS,
                     p->pictureOffset, p->paletteOffset, Layer_GetSpriteEngine(p->layer),
                     &files, p->extendedPalette, size, p->loaded);
    if (p->separateColours) {
        PcSpriteData palette = pc_sprite_colors(paths[3]);
        p->coloursFile = palette.file;
        p->pendingPalette = (PaletteData){.extended = p->extendedPalette,
            .size = palette.bytes, .colours = (void *)palette.data};
        p->colours = &p->pendingPalette;
        p->coloursWaiting = 1;
    }
}

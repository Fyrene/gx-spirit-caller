#include "card.h"
#include "quiz/storage.h"
#include <stdint.h>
#include <string.h>

/* The eight EUR references point to slots of 24 bytes, not host pointers. */
const char *gOv020_QuizFiles[8];
static char paths[8][24];

int pc_quiz_paths(void) {
    const uint32_t base = 0x021aa4a0;
    uint32_t refs[8];
    if (!card_overlay_data(20, 0x021adfbc - base, refs, sizeof refs)) return 0;
    for (int i = 0; i < 8; ++i) {
        if (refs[i] < base ||
            !card_overlay_data(20, refs[i] - base, paths[i], sizeof paths[i]) ||
            !memchr(paths[i], 0, sizeof paths[i]) || !strchr(paths[i], '#')) return 0;
        gOv020_QuizFiles[i] = paths[i];
    }
    return 1;
}

/* EUR stores two rows in NCGR, NCLR, NANR, NCER order. The lower
 * row uses cells directly even though its NANR is present. */
SpriteFiles pc_quiz_sets[2];
char gOv020_ResultNumberFormat[12];
const char *gOv020_BgFiles[6];
static char graphics[14][32];

static char *graphic(uint32_t address, int slot) {
    char *path = graphics[slot];
    if (address < 0x021aa4a0 ||
        !card_overlay_data(20, address - 0x021aa4a0, path, sizeof graphics[slot]) ||
        !memchr(path,0,sizeof graphics[slot]) || !*path) return NULL;
    return path;
}
int pc_quiz_graphics(void) {
    uint32_t bg[6], sprites[2][4];
    char *format = gOv020_ResultNumberFormat;
    if (!card_overlay_data(20, 0x021ae040 - 0x021aa4a0, format, 12) ||
        !memchr(format,0,12) || strlen(format) > 10) return 0;
    char *conversion = strchr(format,'%');
    if (!conversion || conversion[1] != 'd' || strchr(conversion+2,'%')) return 0;
    if (!card_overlay_data(20, 0x021adf68 - 0x021aa4a0, bg, sizeof bg) ||
        !card_overlay_data(20, 0x021adf9c - 0x021aa4a0, sprites, sizeof sprites)) return 0;
    for (int i = 0; i < 6; ++i) {
        gOv020_BgFiles[i] = graphic(bg[i], i);
        if (!gOv020_BgFiles[i]) return 0;
    }
    for (int i = 0; i < 2; ++i) {
        SpriteFiles *set = &pc_quiz_sets[i];
        int slot = 6 + 4*i;
        set->ncgr = graphic(sprites[i][0],slot);
        set->nclr = graphic(sprites[i][1],slot+1);
        set->nanr = graphic(sprites[i][2],slot+2);
        set->ncer = graphic(sprites[i][3],slot+3);
        if (!set->ncgr || !set->nclr || !set->ncer || !set->nanr) return 0;
    }
    return 1;
}

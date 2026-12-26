#include "game/ov018_core.h"
#include "title_files.h"

/* EUR overlay 18 at 021ad738. The original C background table
 * references these strings by name. Paths are relative to the ROM. */
char gOv018_PathGx1J[] = "Title/GX_1_J.LZ5bg";
char gOv018_PathSs1J[] = "Title/SS_1_J.LZ5bg";
char gOv018_PathGx2J[] = "Title/GX_2_J.LZ5bg";
char gOv018_PathSs2J[] = "Title/SS_2_J.LZ5bg";
char gOv018_PathTitleJ[] = "Title/Title_J.LZ5bg";
char gOv018_PathMaruC[] = "Title/MaruC.LZ5bg";
char gOv018_PathGx1E[] = "Title/GX_1_E.LZ5bg";
char gOv018_PathSc1E[] = "Title/SC_1_E.LZ5bg";
char gOv018_PathGx2E[] = "Title/GX_2_E.LZ5bg";
char gOv018_PathSc2E[] = "Title/SC_2_E.LZ5bg";
char gOv018_PathTitleE[] = "Title/Title_E.LZ5bg";
char gOv018_PathMaruCE[] = "Title/MaruC_E.LZ5bg";
char gOv018_PathUeGamen[] = "Title/UeGamen.LZ5bg";
char gOv018_PathSitaGamen[] = "Title/SitaGamen.LZ5bg";

/* 021ad798, 79c, 7a0 and 7a4 are columns, not four arrays. */
#define SET(name) { .ncgr = "Title/" name ".LZncgr", .nclr = "Title/" name ".LZnclr", \
                    .nanr = "Title/" name ".LZnanr", .ncer = "Title/" name ".LZncer" }
static const SpriteFiles files[][SPRITE_SETS] = {
    {SET("StartObj_01"), SET("Uzu_J")},
    {SET("StartObj_01"), SET("Uzu_E")},
    {SET("StartObj_G"), SET("Uzu_E")},
    {SET("StartObj_F"), SET("Uzu_E")},
    {SET("StartObj_I"), SET("Uzu_E")},
    {SET("StartObj_S"), SET("Uzu_E")}
};
#undef SET
const SpriteFiles *pc_title_files(unsigned language, unsigned set) {
    if (language >= sizeof files / sizeof files[0] || set >= SPRITE_SETS)
        return 0;
    return &files[language][set];
}

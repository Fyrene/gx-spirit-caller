/* Paths of the hit maps, of the walk maps, and of the areas with one spot lighter. */
#include "game/ov011_core.h"

extern char gOv011_PathAreaAtari[], gOv011_PathTyuouAtari[], gOv011_PathNisiAtari[];
extern char gOv011_PathMinamiAtari[], gOv011_PathHigasiAtari[], gOv011_PathKitaAtari[];

/* The DS split this array at AREA_WEST to index the neighbouring spot table. */
char *gOv011_HitMapPaths[1 + AREAS] = {
    gOv011_PathAreaAtari, gOv011_PathTyuouAtari,
    gOv011_PathNisiAtari, gOv011_PathMinamiAtari, gOv011_PathHigasiAtari, gOv011_PathKitaAtari,
};

extern char gOv011_PathTyuouArukiAtari[], gOv011_PathNisiArukiAtari2[];
extern char gOv011_PathMinamiArukiAtari[], gOv011_PathHigasiArukiAtari[], gOv011_PathKitaArukiAtari[];
extern char gOv011_PathTAcademy[], gOv011_PathTMichi[], gOv011_PathTMori1[], gOv011_PathTMori2[];
extern char gOv011_PathNMichi[], gOv011_PathNMori2[], gOv011_PathNKaigan1[];
extern char gOv011_PathNKaigan2[], gOv011_PathNMori1[], gOv011_PathNMinato[], gOv011_PathNGake[];
extern char gOv011_PathMMichi[], gOv011_PathMKawa2[], gOv011_PathMKohan[], gOv011_PathMKaigan3[];
extern char gOv011_PathMKaigan2[], gOv011_PathMKawa1[], gOv011_PathMKaigan1[];
extern char gOv011_PathMMori1[], gOv011_PathMMori2[], gOv011_PathMMori3[];
extern char gOv011_PathHMiti[], gOv011_PathHMori[], gOv011_PathHKaigan[], gOv011_PathHSunahama[];
extern char gOv011_PathKMori[], gOv011_PathKKaigan[], gOv011_PathKYama[];

/* What the ground of each area is like, for the path; and the areas with one spot lighter. */
WalkMapPaths gOv011_WalkMapPaths = {
    {
        0,
        gOv011_PathTyuouArukiAtari, gOv011_PathNisiArukiAtari2, gOv011_PathMinamiArukiAtari,
        gOv011_PathHigasiArukiAtari, gOv011_PathKitaArukiAtari,
    },
    {
        {
            gOv011_PathTAcademy, gOv011_PathTMichi, gOv011_PathTMori1, gOv011_PathTMori2,
        },
        {
            gOv011_PathNMichi, gOv011_PathNMori2, gOv011_PathNKaigan1, gOv011_PathNKaigan2,
            gOv011_PathNMori1, gOv011_PathNMinato, gOv011_PathNGake,
        },
        {
            gOv011_PathMMichi, gOv011_PathMKawa2, gOv011_PathMKohan, gOv011_PathMKaigan3,
            gOv011_PathMKaigan2, gOv011_PathMKawa1, gOv011_PathMKaigan1, gOv011_PathMMori1,
            gOv011_PathMMori2, gOv011_PathMMori3,
        },
        {
            gOv011_PathHMiti, gOv011_PathHMori, gOv011_PathHKaigan, gOv011_PathHSunahama,
        },
        {
            gOv011_PathKMori, gOv011_PathKKaigan, gOv011_PathKYama,
        },
    },
};

#include "game/ov011_core.h"
#include <stdlib.h>

/* Where the player is, for a command of the scripts: returns the picture for it, and in spot the
 * colour of the place, or the spot when no place is touched.
 *
 * The colour of a place counts as its number, which is wrong for three of them: the Light House
 * gets picture 0, Seven Spirit Gates that of the Coliseum, and Dried Well that of the Haunted
 * Dorm. */
int Ov011_GetPlayerPicture(int *area, int *spot) {
    MapWork *map = &gOv011_Map;
    int colour = Ov011_GetHitMapColour(data_ov011_021d4000.work.playerX >> 12,
        data_ov011_021d4000.work.playerY >> 12) & 0xf;

    *area = data_ov011_021d4000.work.area;
    if (*area < 1 || *area > AREAS)
        abort();
    if (data_ov011_021d4000.work.touchedPlace != 0) {
        *spot = map->touchedPlace;
        int number = map->touchedPlace & 0xf;
        if (number < 1 || number > AREA_PLACES)
            abort();
        return PLACE_PICTURE(map->area, number - 1);
    }
    *spot = colour;
    /* Index zero reads the final byte of the preceding row on DS.
     * Never inspect an adjacent host pointer for the first area. */
    if (!colour) {
        if (map->area == AREA_CENTRE)
            abort();
        return gOv011_SpotPictures[map->area - 2][AREA_SPOTS - 1];
    }
    return SPOT_PICTURE(map->area, colour);
}

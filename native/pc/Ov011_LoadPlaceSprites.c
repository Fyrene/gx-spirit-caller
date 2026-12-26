#include "game/ov011_core.h"
#include "cell_set.h"
#include <stdlib.h>

/* Loads the buildings of an area in place of the last ones. */
void Ov011_LoadPlaceSprites(int area) {
    MapWork *map = &gOv011_Map;

    if (data_ov011_021d4000.work.placeLoaded[0] != 0) {
        SpriteSet_Free(map->placeAnimations, map->placeSprites, map->placeLoaded);
    }
    func_0201e7e0();
    if (area < 1 || area > AREAS)
        abort();
    const SpriteFiles *files = area == AREA_NORTH ? &gOv011_NorthFiles : &gOv011_PlaceFiles[area - 1];
    pc_load_cell_set(&map->placeAnimations, &map->placeCells, map->placeSprites,
        sizeof map->placeSprites / sizeof map->placeSprites[0], 0x6800, 0xe0,
        ENGINE_MAIN, files, 0, 4 * PALETTE_SIZE, map->placeLoaded);
}

#include "game/ov011_core.h"
MapScene data_ov011_021d4000;
MapRandom data_02102c64;
ListedBlock *gOv000_BlockList;

int pc_create_map_finder(MapWork *map) {
    if (map != &gOv011_Map || map->pathFinder)
        return 0;
    Ov011_CreatePathFinder(&gOv011_Map.pathFinder);
    return map->pathFinder != NULL;
}

#include "game/ov011_core.h"
MapScene gOv011_MapScene;
MapRandom gRandom;
ListedBlock *gOv000_BlockList;

int pc_create_map_finder(MapWork *map) {
    if (map != &gOv011_Map || map->pathFinder)
        return 0;
    Ov011_CreatePathFinder(&gOv011_Map.pathFinder);
    return map->pathFinder != NULL;
}

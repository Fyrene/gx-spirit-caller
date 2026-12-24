#include <stddef.h>
#include "game/ov011_core.h"
const unsigned layout[] = {
    sizeof(void *),sizeof(MapWork),offsetof(MapWork,view),offsetof(MapWork,hitMapTiles),
    offsetof(MapWork,hitMap),offsetof(MapWork,pathFinder),sizeof(MapPerson)
};

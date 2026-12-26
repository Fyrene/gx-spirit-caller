#include "game/ov000_story.h"

char *Ov000_GetLabelTiles(const Label *label) {
    int layer = label->engine == ENGINE_MAIN ? LAYER_OBJ : LAYER_DB_OBJ;
    return (char *)Layer_GetTiles(layer) + label->tiles;
}

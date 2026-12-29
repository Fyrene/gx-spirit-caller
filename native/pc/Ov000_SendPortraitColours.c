#include "game/ov000_story.h"
#include "script_sprite.h"
#include <stdlib.h>

/* The SDK's temporary image and palette proxies do not escape this
 * callback. Send the same data to the selected native OBJ bank. */
void Ov000_SendPortraitColours(Portrait *portrait) {
    if (!portrait->coloursWaiting)
        return;
    int engine = Layer_GetSpriteEngine(portrait->layer);
    PaletteData *palette = portrait->colours;
    if ((engine != ENGINE_MAIN && engine != ENGINE_SUB) || !palette ||
        !palette->colours || palette->size < portrait->paletteSize)
        abort();
    PcScriptSprite target = {.screen = engine == ENGINE_SUB};
    target.set.flags = palette->extended != 0;
    Script_UploadSpritePalette(&target, palette->colours, portrait->paletteOffset, portrait->paletteSize);
    Memory_FreeBlock(portrait->coloursFile);
    portrait->coloursFile = NULL;
    portrait->coloursWaiting = 0;
}

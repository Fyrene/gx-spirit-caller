#include "script_sprite.h"
#include "script_providers.h"
int Script_DrawSprite(void *arg) {
    PcScriptSprite *o = arg;
    if (o->active && o->visible) {
        if (o->single) {
            if (!o->wait || !o->busy)
                Script_AddSprite(o);
        } else
            Script_AddAnimatedSprites(o);
        if (o->animate && o->palette)
            Script_StepSpritePalette(o);
    }
    return 1;
}

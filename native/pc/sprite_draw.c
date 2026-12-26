#include "script_sprite.h"
#include "script_providers.h"
int func_02029204(void *arg) {
    PcScriptSprite *o = arg;
    if (o->active && o->visible) {
        if (o->single) {
            if (!o->wait || !o->busy)
                func_020294c0(o);
        } else
            func_02029a88(o);
        if (o->animate && o->palette)
            func_02029f74(o);
    }
    return 1;
}

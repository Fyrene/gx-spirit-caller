#include "game/ov006_core.h"


int Ov006_OpenModelView(ModelView *view) {
    Script_Start(view->script = Script_Open(duel_script_header(PC_CARD_MODEL)));
    Script_SetSharedValue(4, gSave.language);
    Ov006_LoadModelBackground(view);
    return 1;
}

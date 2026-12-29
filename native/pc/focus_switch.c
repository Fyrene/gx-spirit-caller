#include "card_focus.h"
#include "card_text.h"
#include "life_hud.h"
#include "script_data.h"
#include <stdlib.h>
#include <string.h>
extern int gManualSort, gDepthBufferW;
extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned, unsigned);
_Alignas(8) extern unsigned char gOv002_SubBg3Transform[40];

void Ov002_SetCardTextVisible(PcCardFocus *focus, int active) {
    if (active) {
        pc_prepare_focus_layers();
        if (!focus->script)
            focus->script = Script_Open(duel_script_header(PC_FOCUS_SCRIPT));
        if (!Script_Start(focus->script))
            abort();
        Script_SetSharedValue(0, Script_GetSharedValue(0) | 4);
    } else {
        if (focus->script) {
            Script_Close(focus->script);
            focus->script = NULL;
        }
        Script_SetSharedValue(0, Script_GetSharedValue(0) & ~4u);
    }
    CardText_SetVisible(active);
}

void Ov002_SetCardTextView(int flag) {
    /* The 16-byte BG3 affine destination is followed by the view flag
     * in the shared storage (022d0ff4). */
    memcpy(gOv002_SubBg3Transform + 16, &flag, sizeof flag);
    if (flag) {
        Ov002_SetDuelStatusVisible(&gOv002_DuelStatus, 0);
        Ov002_SetCardTextVisible(&gOv002_CardTextView, 1);
    } else {
        Ov002_SetCardTextVisible(&gOv002_CardTextView, 0);
        Ov002_SetDuelStatusVisible(&gOv002_DuelStatus, 1);
    }
    gManualSort = 1;
    gDepthBufferW = !flag;
}

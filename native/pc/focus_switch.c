#include "card_focus.h"
#include "card_text.h"
#include "life_hud.h"
#include "script_data.h"
#include <stdlib.h>
#include <string.h>
extern int gManualSort, gDepthBufferW;
extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned, unsigned);
_Alignas(8) extern unsigned char data_ov002_022d0fe4[40];

void func_ov002_022b5180(PcCardFocus *focus, int active) {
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

void func_ov002_0229a414(int flag) {
    /* The 16-byte BG3 affine destination is followed by the view flag
     * in the shared storage (022d0ff4). */
    memcpy(data_ov002_022d0fe4 + 16, &flag, sizeof flag);
    if (flag) {
        func_ov002_022b303c(&data_ov002_022d1af8, 0);
        func_ov002_022b5180(&data_ov002_022d1b64, 1);
    } else {
        func_ov002_022b5180(&data_ov002_022d1b64, 0);
        func_ov002_022b303c(&data_ov002_022d1af8, 1);
    }
    gManualSort = 1;
    gDepthBufferW = !flag;
}

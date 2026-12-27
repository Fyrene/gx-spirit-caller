#include "game/ov009_core.h"
#include "sprite_list.h"

extern void Object3d_Finish(void);        /* frees the 3D objects */
extern int Scene_ReturnToPrevious(void);         /* goes back to the scene before, if there is one */
#include "geometry_buffer.h"
#include <stdio.h>
#include <stdlib.h>

/* Third step: frees everything and leaves, to the credits if their password was typed. */
void pc_discard_password(void) {
    if (gOv009_Password.step != 1 && gOv009_Password.step != 2)
        return;
    Ov009_EndKeypad(&gOv009_Keypad);
    Ov009_EndDisplay(&gOv009_Display);
    ScriptPlayer_Finish();
    pc_release_sprite_lists();
    Object3d_Finish();
    GameText_Free();
    CardData_Free();
    Text_FreeFonts();
    Memory_FreeGroups();
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    pc_geometry_release();
}

int Ov009_FinishPassword(void) {
    pc_discard_password();
    if (gSharedState.creditsByPassword != 0) {
        fputs("Password requested unported credits overlay 21\n", stderr);
        abort();
    }
    return Scene_ReturnToPrevious() == 0;
}

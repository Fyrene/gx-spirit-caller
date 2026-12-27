#include "game/ov008_core.h"

/* Starts the script of a pack that opens on the upper screen, with no pictures for the cards yet.
 * The EUR call passes the header, whose low bit is already clear. Start the
 * newly opened slot without treating the serialized header as a host slot. */
void Ov008_StartOpeningScript(void) {
    char *path;
    int i;

    gOv008_Info.opening = Script_Open(duel_script_header(PC_SHOP_OPENING));
    if (!Script_Start(gOv008_Info.opening))
        abort();
    ScriptObject_SetValue(Script_FindObject(gOv008_Info.opening, OBJECT_3D, 0), VALUE_PICTURE, 1);
    path = gOv008_PathNoCard;
    for (i = 0; i < CARDS_IN_PACK + 1; i++) {
        Script_SetPath(i + 1, path);
    }
}

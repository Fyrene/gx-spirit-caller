#include "game/ov009_core.h"

/* The EUR resource loader resolves the picture script. */

/* Shows the card with its text on the upper screen, or goes back to the digits. */
int Ov009_SetDisplayCardShown(Display *display, int shown) {
    Script *script;

    display->cardShown = shown;
    script = display->script;
    if (shown != 0) {
        if (script == 0) {
            display->script = Script_Open(duel_script_header(PC_PASSWORD_CARD));
            Script_Start(display->script);
            Ov009_SetDisplayCard(display, display->card, 1);
        }
        Script_SetPath(PATH_CARD, display->path);
        CardText_Init(1, 2);
    } else {
        if (script != 0) {
            Script_Close(script);
            display->script = 0;
        }
    }
    CardText_SetVisible(display->cardShown);
    return 1;
}

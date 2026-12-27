#include "game/ov009_core.h"
#include "card.h"
#include <string.h>

DuelCardTables gOv009_GameText;
_Alignas(4) char gOv009_FontBuffer[0x90000];
Button gOv009_Buttons[20];
_Static_assert(sizeof(Button) == 12, "EUR password buttons");
u8 gOv009_CursorTiles[16];
u16 gOv009_CursorColours[6];

static char upper[4][24], lower[4][28];
SpriteFiles gOv009_DisplayFiles = {upper[0], upper[1], upper[2], upper[3]};
SpriteFiles gOv009_KeypadFiles = {lower[0], lower[1], lower[2], lower[3]};
char gOv009_PathBgUe[24], gOv009_PathCursorUe[28], gOv009_CardPathFormat[20];
char gOv009_PathBgBackground[32], gOv009_PathDialogBase01[28], gOv009_PathObjNumDp[28];
char gOv009_PathCursorSita[28], gOv009_PathDialogUnite01[32];

extern int Ov009_InitPassword(void), Ov009_RunPassword(void), Ov009_FinishPassword(void);
Ov009Step gOv009_PasswordSteps[] = {Ov009_InitPassword, Ov009_RunPassword, Ov009_FinishPassword, NULL};

static int read_data(unsigned address, void *dst, size_t size) {
    return card_overlay_data(9, address - 0x021aa4a0, dst, size);
}

static int path(unsigned address, char *out, size_t size) {
    return read_data(address, out, size) && *out && memchr(out, 0, size);
}

/* SpriteFiles are four relocated pointers in EUR. Copy each referenced
 * string inside the overlay bounds, never the pointer array itself. */
static int sprite_paths(unsigned address, SpriteFiles *set, size_t size) {
    unsigned refs[4];
    return read_data(address, refs, sizeof refs) &&
           path(refs[0],set->ncer,size) && path(refs[1],set->nanr,size) &&
           path(refs[2],set->ncgr,size) && path(refs[3],set->nclr,size);
}

int pc_password_resources(void) {
    gOv009_Password = (Password){0};
    gOv009_GameText = (DuelCardTables){0};
    return duel_script_header(PC_PASSWORD_KEYPAD) && duel_script_header(PC_PASSWORD_CARD) &&
           sprite_paths(0x021ad83c,&gOv009_DisplayFiles,sizeof upper[0]) &&
           sprite_paths(0x021ad858,&gOv009_KeypadFiles,sizeof lower[0]) &&
           read_data(0x021ada18,gOv009_Buttons,sizeof gOv009_Buttons) &&
           read_data(0x021ad82c,gOv009_CursorTiles,sizeof gOv009_CursorTiles) &&
           read_data(0x021ad84c,gOv009_CursorColours,sizeof gOv009_CursorColours) &&
           path(0x021ad960,gOv009_PathBgUe,sizeof gOv009_PathBgUe) &&
           path(0x021ad978,gOv009_PathCursorUe,sizeof gOv009_PathCursorUe) &&
           path(0x021ad994,gOv009_CardPathFormat,sizeof gOv009_CardPathFormat) &&
           path(0x021adb08,gOv009_PathBgBackground,sizeof gOv009_PathBgBackground) &&
           path(0x021adb28,gOv009_PathDialogBase01,sizeof gOv009_PathDialogBase01) &&
           path(0x021adb44,gOv009_PathObjNumDp,sizeof gOv009_PathObjNumDp) &&
           path(0x021adb60,gOv009_PathCursorSita,sizeof gOv009_PathCursorSita) &&
           path(0x021adb7c,gOv009_PathDialogUnite01,sizeof gOv009_PathDialogUnite01);
}

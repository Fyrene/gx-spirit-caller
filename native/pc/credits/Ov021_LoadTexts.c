#include "game/ov021_core.h"

extern void Text_LoadFontsTo(int fonts, char *buffer, int size);

/* First step: fonts and texts. */
int Ov021_LoadTexts(void) {
    Text_LoadFontsTo(4, gOv021_FontBuffer, 0x80000);
    Text_SetLanguage(gSave.language);
    pc_bind_card_tables(&gOv021_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    gSharedState.extraFrames = 0;
    gOv021_Credits.step = STEP_START;
    return 1;
}

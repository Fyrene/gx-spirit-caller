/* Typed storage for EUR overlay 19. String formats follow the resource
 * table at 021b5a18, including localized portraits and Shift-JIS stars. */
#include "game/ov019_core.h"
#include "story_scene.h"

Dialog gOv019_Dialog;
DuelCardTables gOv019_GameText;
char gOv019_TextBuffer[0x500];
char *gOv019_PortraitPalettes[2];
const SpriteFiles gOv019_PdaSpriteFiles = {
    "/MyRoom/PDA/PDA_Obj.LZncer", "/MyRoom/PDA/PDA_Obj.LZnanr",
    "/MyRoom/PDA/PDA_Obj.LZncgr", "/MyRoom/PDA/PDA_Obj.LZnclr"
};
char gOv019_NumberFormat[] = "%02d";
char gOv019_PathSensekiUe[] = "/MyRoom/PDA/Senseki_Ue.LZ5bg";
char gOv019_PathSensekiSita[] = "/MyRoom/PDA/Senseki_Sita.LZ5bg";
char gOv019_PathSensekiIta[] = "/MyRoom/PDA/Senseki_Ita.LZ5bg";
char gOv019_PathNameBar[] = "/MyRoom/PDA/Name_Bar.LZ5bg";
char gOv019_PathTuyosaBar[] = "/MyRoom/PDA/Tuyosa_Bar.LZ5bg";
char gOv019_PathDialogBase[] = "/Common/dialog_base%02d.LZ5bg";
char gOv019_PathDialogUnite[] = "/Common/dialog_unite%02d.LZ5bg";
#define PORTRAIT_PATHS(code, suffix) \
    char gOv019_PathBustup##code##Ncer[] = "/Bustup/bu%03d" suffix ".LZNCER"; \
    char gOv019_PathBustup##code##Nanr[] = "/Bustup/bu%03d" suffix ".LZNANR"; \
    char gOv019_PathBustup##code##Ncgr[] = "/Bustup/bu%03d" suffix ".LZNCGR"; \
    char gOv019_PathBustup##code##Nclr[] = "/Bustup/bu%03d" suffix ".LZNCLR"
PORTRAIT_PATHS(, "");
PORTRAIT_PATHS(J, "_j");
PORTRAIT_PATHS(E, "_e");

#define EMPTY_STAR "\x81\x99"
#define FULL_STAR "\x81\x9a"
char *gOv019_Strengths[] = {
    EMPTY_STAR EMPTY_STAR EMPTY_STAR EMPTY_STAR EMPTY_STAR,
    FULL_STAR EMPTY_STAR EMPTY_STAR EMPTY_STAR EMPTY_STAR,
    FULL_STAR FULL_STAR EMPTY_STAR EMPTY_STAR EMPTY_STAR,
    FULL_STAR FULL_STAR FULL_STAR EMPTY_STAR EMPTY_STAR,
    FULL_STAR FULL_STAR FULL_STAR FULL_STAR EMPTY_STAR,
    FULL_STAR FULL_STAR FULL_STAR FULL_STAR FULL_STAR
};

void pc_reset_duelist_list(void) {
    gOv019_SceneState = (SceneState){0};
    gOv019_Dialog = (Dialog){0};
    gOv019_Info = (DuelistInfo){0};
    gOv019_List = (DuelistList){0};
    gOv019_PortraitPalettes[0] = gOv019_PortraitPalettes[1] = NULL;
}

void pc_close_duelist_list(void) {
    if (gOv019_SceneState.step == 1 || gOv019_SceneState.step == 2)
        Ov019_FinishDuelistList();
}

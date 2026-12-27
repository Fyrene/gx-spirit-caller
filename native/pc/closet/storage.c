/* Native owners for EUR overlay 17. Keep the order of the two original
 * button tables without relying on adjacency of independent C objects. */
#include "game/ov017_core.h"
#include "story_scene.h"

DuelCardTables gOv017_GameText;
Dialog gOv017_Dialog;
ClosetPlayer gOv017_Player;
ClosetMenu gOv017_Menu;
ChoiceList gOv017_List;
char *gOv017_PlayerPalettes[3];
char gOv017_NanrPath[64], gOv017_NcgrPath[64], gOv017_NclrPath[64];
Button *const pc_closet_buttons[5] = {
    &gOv017_ClothesButton, &gOv017_DiskButton, &gOv017_SpiritButton, &gOv017_TitleButton,
    &gOv017_BackButton
};
Button *const pc_choice_buttons[2] = {&gOv017_ListOkButton, &gOv017_ListBackButton};
u8 gOv017_TimeCharacters[] = "0123456789:";
char gOv017_PathClosetUebg[] = "Closet/closet_uebg.LZ5bg";
char gOv017_PathClosetSitabg[] = "/Closet/closet_sitabg.LZ5bg";
char gOv017_PathClosetSitaAlpha[] = "/Closet/closet_sita_alpha.LZ5bg";
char gOv017_PathMenuBar[] = "/Closet/closet_bar.LZ5bg";
char gOv017_PathListBar[] = "/Closet/closet_bar.LZ5bg";
char gOv017_PathTimeIcon[] = "/Closet/TimeIcon.LZ5bg";
char gOv017_PathHuku[] = "/Closet/closet_Huku.LZ5bg";
char gOv017_PathDisck[] = "/Closet/closet_Disck.LZ5bg";
char gOv017_PathSeirei[] = "/Closet/closet_Seirei.LZ5bg";
char gOv017_PathSyougo[] = "/Closet/closet_Syougo.LZ5bg";
char gOv017_PathNameBar[] = "/MyRoom/PDA/Name_Bar.LZ5bg";
char gOv017_PathEffectWindow[] = "/Bustup/MojiWaku_2.LZ5bg";
char gOv017_PathMojiWaku2[] = "/Bustup/MojiWaku_2.LZ5bg";
char gOv017_PathDialogBase[] = "/Common/dialog_base%02d.LZ5bg";
char gOv017_PathDialogUnite[] = "/Common/dialog_unite%02d.LZ5bg";
#define PART_PATHS(part, base) \
    char gOv017_Path##part##Ncer[] = base ".LZNCER"; \
    char gOv017_Path##part##Nanr[] = base ".LZNANR"; \
    char gOv017_Path##part##Ncgr[] = base ".LZNCGR"; \
    char gOv017_Path##part##Nclr[] = base ".LZNCLR"
PART_PATHS(Hair, "/CharaMake/hair/hair%02d");
PART_PATHS(Face, "/CharaMake/face/face%02d");
PART_PATHS(Wear, "/CharaMake/wear/wear%02d");
PART_PATHS(Disk, "/CharaMake/disc/disk%02d");
PART_PATHS(Bustup, "/Bustup/bu%03d");

void pc_reset_closet(void) {
    gOv017_SceneState = (SceneState){0};
    gOv017_Menu = (ClosetMenu){0};
    gOv017_Player = (ClosetPlayer){0};
    gOv017_List = (ChoiceList){0};
    gOv017_Dialog = (Dialog){0};
}

void pc_close_closet(void) {
    if (gOv017_SceneState.step == 1 || gOv017_SceneState.step == 2)
        Ov017_FinishCloset();
}

#include "game/ov014_core.h"

CharaMakeScene gOv014_Scene;
YesNoDialog gOv014_Dialog;
_Alignas(32) char gOv014_FontMemory[FONT_MEMORY_SIZE];
char *gOv014_PlayerPalettes[2];

char gOv014_PathBottanNcer[] = "/CharaMake/bottan.LZncer";
char gOv014_PathBottanNanr[] = "/CharaMake/bottan.LZnanr";
char gOv014_PathBottanNcgr[] = "/CharaMake/bottan.LZncgr";
char gOv014_PathBottanNclr[] = "/CharaMake/bottan.LZnclr";
char gOv014_PathBg[] = "/CharaMake/bg.LZ5bg";
char gOv014_PathDialogBase[] = "/Common/dialog_base01.LZ5bg";
char gOv014_PathDialogUnite[] = "/Common/dialog_unite01.LZ5bg";
char gOv014_PathCursor01[] = "/CharaMake/cursor_01.LZ5bg";
char gOv014_PathCursor02[] = "/CharaMake/cursor_02.LZ5bg";
char gOv014_PathCursor03[] = "/CharaMake/cursor_03.LZ5bg";

/* FaceNclr crosses the artificial EUR split at 021b4f20. */
#define PART_PATHS(part, stem) \
    char gOv014_Path##part##Ncer[] = "/CharaMake/" stem ".LZNCER"; \
    char gOv014_Path##part##Nanr[] = "/CharaMake/" stem ".LZNANR"; \
    char gOv014_Path##part##Ncgr[] = "/CharaMake/" stem ".LZNCGR"; \
    char gOv014_Path##part##Nclr[] = "/CharaMake/" stem ".LZNCLR"
PART_PATHS(Hair, "hair/hair%02d");
PART_PATHS(Face, "face/face%02d");
PART_PATHS(Wear, "wear/wear01");
PART_PATHS(Disk, "disc/disk01");

extern void pc_init_keyboard(void);
extern void pc_release_keyboard(void);

/* A fresh overlay starts with zero state. Opening the keyboard again
 * within this scene must preserve both the chosen name and the player. */
void pc_init_creation(void) {
    gOv014_Scene = (CharaMakeScene){0};
    gOv014_Menu = (CharaMakeMenu){0};
    gOv014_Player = (CharaMakePlayer){0};
    gOv014_Dialog = (YesNoDialog){0};
    gOv014_PlayerPalettes[0] = gOv014_PlayerPalettes[1] = NULL;
    pc_init_keyboard();
}

/* Window close releases the current phase without accepting the menu. */
void pc_release_creation(void) {
    int step = gOv014_Scene.step;
    if (step == STEP_INIT || step == STEP_END)
        return;
    if (step == STEP_KEYBOARD)
        pc_release_keyboard();
    if (step == STEP_UPDATE || step == STEP_FINISH) {
        if (!gOv014_Scene.nameFirst) {
            SpriteSet *set = &gOv014_Menu.sprites;
            if (set->files[0])
                SpriteSet_Free(set->animationBank, &set->sprite, set->files);
            Ov014_FreePlayerSprites(&gOv014_Player);
        }
        SpriteList_Free(ENGINE_SUB);
        SpriteList_Free(ENGINE_MAIN);
        Text_FreeFonts();
    }
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
}

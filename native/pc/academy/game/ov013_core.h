/* game/ov013_core.h: overlay 13, Duel Academy.
 *
 * The player chooses where to go (store, classroom and so on), three places on each page of the
 * menu. The upper screen shows a picture of the place, a script runs there, and after that the menu
 * comes back, or the scene ends because of what was chosen in the script. The scene runs on top of
 * overlay 0, which has the windows, the menus, the scripts and the fades.
 *
 * Here the main engine has the lower screen. The scripts use BSC files, the pictures
 * /BustupBG/b_bg*. The table of scenes in main (gSceneTable) calls the scene "Academia".
 *
 * The code was probably made from that of the player's room, overlay 12: some paths, some variables
 * and four steps of Ov013_UpdateAcademy are about the room and have no use here. */
#ifndef GAME_OV013_CORE_H_
#define GAME_OV013_CORE_H_

#include "game/ov000_story.h"
#include "card_storage.h"
#include <nitro/g3.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>
#include "display_regs.h"

/* Texts of the game. */
enum {
    TEXT_THIS_IS_YOUR_ROOM = 0x515,
    TEXT_ROOM_HEADINGS = 0x51d,     /* "Bed", "Duelist Menu", ... */
    TEXT_ROOM_CHOICES = 0x521,      /* "Save\nSleep", ... */
    TEXT_THIS_IS_THE_CAMPUS = 0x709,
    TEXT_WHERE_WILL_YOU_GO = 0x70a,
    TEXT_ANOTHER_PLACE = 0x70b,     /* "Go to a different location" */
    TEXT_PLACES = 0x70c             /* + PLACE_... */
};

enum {
    PLACE_STORE,
    PLACE_REFERENCE_ROOM,
    PLACE_CLASSROOM,
    PLACE_CHANCELLORS_OFFICE,
    PLACE_CROWLERS_OFFICE,
    PLACE_INFIRMARY,
    PLACE_OFFICIAL_FIELD,
    PLACE_PRACTICE_FIELD
};
#define PLACES_ON_PAGE 3
#define MENU_CHOICES 4
#define CHOICE_NEXT_PAGE -1

/* The people in the store: Store_GetClerk. */
enum { CLERK_NONE, CLERK_TOME, CLERK_SEIKO, CLERK_SEIKO_LATE };

/* AcademyWork.step */
enum {
    STEP_CHOOSE_PLACE,
    STEP_HIDE_WINDOW,
    STEP_SHOW_PICTURE,
    STEP_ARRIVE,
    STEP_STORY,                     /* a script of the story runs */
    STEP_START_ARRIVAL,             /* the scripts when the player comes */
    STEP_ARRIVAL,
    STEP_START_AFTERWARDS,          /* the scripts after the menu of the place */
    STEP_AFTERWARDS,
    STEP_PLACE_MENU,                /* the script with the menu of the place */
    STEP_HIDE_WINDOW_2,
    STEP_HIDE_PICTURE,
    STEP_BACK_TO_MENU,
    STEP_ROOM_MENU,                 /* this and the next one: from the player's room, no use */
    STEP_ROOM_CHOICE,
    STEP_FADE_OUT,
    STEP_ROOM_WAIT,                 /* and these two */
    STEP_ROOM_SCRIPT
};

/* Overlay 0 owns the native button callback and its host-sized arguments. */

typedef struct {
    char pad000[0x70];
    Allocator allocator;            /* 0x070: also gOv013_Allocator */
    char pad080[0xa4];
    Ov000Button tasks[1];
    char pad138[4];
    int scrollX, scrollY;           /* 0x13c: of BG1 of both screens */
    char pad144[0xc];
    int unk150;                     /* how to load newBackground */
    u32 roomObject : 4, : 28;       /* 0x154: from the room: bed, closet, ... from 1 */
    u32 timer : 8, waitTimer : 8, storyShown : 1, : 15;     /* 0x158 */
    u32 : 16, step : 8, : 8;        /* 0x15c */
    u32 unk160 : 8, : 24;
    char pad164[4];
    u32 : 16, page : 2, place : 3, : 11;                    /* 0x168 */
    signed char choices[MENU_CHOICES];                      /* 0x16c: PLACE_ or CHOICE_NEXT_PAGE */
    u32 fade : 8, : 24;             /* 0x170: of the picture, from 255 to 0 */
    int scripts;                    /* 0x174: a bit for each script that has to run */
    int script;                     /* 0x178: the next one */
    u32 cameBack : 1, : 31;         /* 0x17c: from a scene that began here, like the shop */
    char pad180[4];
    char menuText[0x84];            /* checked before appending each menu choice */
    void *unk208;                   /* freed at the end; not set here */
    void *newBackground;            /* 0x20c: for the next vertical blank; not set here */
    char pad210[0x388];
} AcademyWork;                      /* 0x598 bytes */

/* gOv013_Work is the second member of gOv013_Scene. The code uses both addresses, and they have to
 * stay as they are to match. A script can also change the place: Ov000_SetAcademyBackground of
 * overlay 0 then sets place, fade and step here. */
typedef struct {
    DuelCardTables gameText;
    AcademyWork work;               /* 0x3c */
} AcademyScene;
extern AcademyScene gOv013_Scene;
#define gOv013_Work (gOv013_Scene.work)
#define gOv013_Allocator (gOv013_Work.allocator)
#define gOv013_MenuText (gOv013_Work.menuText)

extern SceneStep gOv013_AcademySteps[];
extern char gOv013_LineBreak[];

/* Scripts: Tome and Seiko in the store, the reference room (open, coming back, closed), a place
 * where nothing happens, and two for the player's room. */
extern char gOv013_PathShopTome[], gOv013_PathShopSeiko[];
extern char gOv013_PathReference[], gOv013_PathReferenceRet[], gOv013_PathReferenceNo[];
extern char gOv013_PathNoEvent[];
extern char gOv013_PathSave[], gOv013_PathSleep[];

/* The two backgrounds, and other files of the room and the map that are not used here. */
typedef struct {
    unsigned int f00, f04, f08, f0c, f10;
    unsigned char params[12];
    const char *backgrounds[2];
    unsigned int unk28[3];
    const char *roomFiles[12];
} AcademyFiles;
extern const AcademyFiles gOv013_AcademyFiles;

/* The menus of the objects in the player's room. */
typedef struct {
    signed char size, heading, choices, unused;
} RoomMenu;
typedef struct {
    RoomMenu menus[6];
    const char *walkFiles[6];
    int unk30[24];
    const char *testFiles[4];
    int unka0[10];
    const char *mapFiles[5][8];
} RoomMenus;
extern const RoomMenus gOv013_RoomMenus;

/* The steps, in order. */
extern int Ov013_InitAcademy(void);
extern int Ov013_StartAcademy(void);
extern int Ov013_UpdateAcademy(void);
extern int Ov013_FinishAcademy(void);
extern void Ov013_FreeAcademy(void);

extern void Ov013_OnVBlank(void);
extern void Ov013_FreeOptionalWorkBlock(void);          /* frees AcademyWork.unk208 */
extern void Ov013_LoadNewBackground(void);
extern void Ov013_LoadBackgrounds(int unk0);
extern void Ov013_ScrollBackgrounds(void);
extern int Ov013_GetPageCount(void);
extern void Ov013_OpenPlaceMenu(int page);
extern int Ov013_GetPlacePicture(int place);
extern void Ov013_GoToPlace(int place, int atOnce);
extern int Ov013_StartPlaceScript(void);

/* SystemWork and ScriptWork are shared with the room and map. */

extern u32 Academy_GetOpenPlaces(void);                 /* SystemWork.places */
extern int Store_GetClerk(void);                 /* CLERK_... in the store now */
extern int ReferenceRoom_IsOpen(void);                 /* not 0: the reference room is open */
/* The scripts that have to run in the store and in the reference room: 0 when the player comes, 1
 * after the menu of the place. */
extern int Store_ChooseScripts(int afterwards);
extern u32 ReferenceRoom_ChooseScripts(int afterwards);
extern void Store_GetScriptPath(int script, char *path);  /* the path of a script in the store */
extern void ReferenceRoom_GetScriptPath(int script, char *path);  /* in the reference room */
extern void Academy_GetScriptPath(int script, char *path);   /* one of the two */
extern int ReferenceRoom_GiveCard(int bit);              /* gives a card for one of SCRIPT_CL_... */
/* Bits of some scripts that come afterwards, called as in their paths. In the store PRE is a
 * present; in the reference room CL is cleared: a finished tutorial (TT) or duel puzzle (TU). */
enum {
    SCRIPT_PRE_LIST = 0x80,
    SCRIPT_PRE_CARD = 0x100,
    SCRIPT_CL_TT_1 = 0x8000, SCRIPT_CL_TT_2 = 0x10000, SCRIPT_CL_TT_3 = 0x20000,
    SCRIPT_CL_TU_1 = 0x40000, SCRIPT_CL_TU_2 = 0x80000, SCRIPT_CL_TU_3 = 0x100000
};

extern void Duelist_SetPosition(int duelist, int x, int y);   /* 0 is the player: the place on the map */
extern void SysWork_SetArea(int value);
extern void SysWork_SetPlace(u32 place);           /* where the player is now */
#define ACADEMY_FIRST_PLACE 0x75
extern char *STD_ConcatenateString(char *dest, const char *src); /* adds to a string */

/* Overlay 0 and the video registers are declared by the common headers above. */

#endif /* GAME_OV013_CORE_H_ */

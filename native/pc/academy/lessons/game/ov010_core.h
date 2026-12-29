/* game/ov010_core.h: overlay 10, the tutorial and the duel puzzles.
 *
 * Both are lists on the lower screen that open and close like the folders of a file tree. In the
 * tutorial a row without others below it is a text to read, in the other list a puzzle: its name
 * comes up with the button "OK", which starts the duel in the duel scene of main. The upper
 * screen is a picture; beside a tutorial text about one card, it shows that card and its text.
 *
 * The trees, texts and sprites are in /DataRoom. The table of scenes in main (gSceneTable) calls
 * the two scenes "tutorial" and "duel puzzle". Which rows can be seen comes from main:
 * Tutorial_ListShown goes by the chapter of the story, and for a text about a card by whether the player
 * has that card; Puzzle_ListShown goes by the player's level.
 *
 * The parts for scroll bar, button, cursor, layers and title are also in overlay 15, the mail. The
 * overlay runs together with overlay 5, which has the tree and the list. */
#ifndef GAME_OV010_CORE_H_
#define GAME_OV010_CORE_H_

#include "game/ov015_core.h"
#include "cell_set.h"
#include "cell_oam.h"
#include "card_storage.h"
#include "card_text.h"
#include "font.h"
#include <stdlib.h>
#include <string.h>
int GXx_GetMasterBrightness_(volatile u16 *);
/* Cells of the sprites. The parts to touch have a second cell for that. */
enum {
    CELL_RETURN, CELL_RETURN_TOUCHED,
    CELL_BAR_BACK, CELL_BAR_BACK_TOUCHED, CELL_BAR_ON, CELL_BAR_ON_TOUCHED, CELL_BAR_THUMB,
    CELL_BAR_THUMB_TOUCHED,
    CELL_START, CELL_START_TOUCHED = 14,        /* a blue and a green bar for the text "OK" */
    CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, CELL_SOLVED, CELL_UNSOLVED,
    CELL_CARD_PAGE = 51, CELL_CARD_PAGE_TOUCHED
};
/* Animations: "NEW" in each language. */
enum { ANIMATION_NEW = 1, ANIMATION_NEW_GERMAN, ANIMATION_NEW_FRENCH, ANIMATION_NEW_ITALIAN,
    ANIMATION_NEW_SPANISH };
#define ICONS_PER_ROW 2

/* The scene: what the tutorial and the puzzles share. */
enum { MODE_TUTORIAL = 1, MODE_PUZZLES, MODE_3 };       /* nothing sets the last one */
typedef struct {
    int mode;
    SpriteManager sprites;          /* of the upper screen */
    DuelCardTables gameText;
    PcCardText *cardPage;
    int cardWeight;                 /* 0x60: how much of the card can be seen, 0 to 16 */
    int fade, fadeLength;           /* of the whole scene, from or to black */
    SceneStep next;                 /* the scene that follows; 0: back to the one before */
} Scene;                            /* 0x70 bytes */
extern Scene gOv010_Scene;
extern Sprite gOv010_CardSprites[128];
extern SceneStep gOv010_TutorialSteps[], gOv010_PuzzleSteps[];

extern int Ov010_StartScene(int mode);
extern int Ov010_RunSteps(SceneStep *steps);
/* The steps, in order. */
extern int Ov010_StartTutorial(void);
extern int Ov010_StartPuzzles(void);
extern int Ov010_LoadGraphics(void);
extern int Ov010_FadeIn(void);
extern int Ov010_UpdateScene(void);
extern int Ov010_FadeOut(void);
extern int Ov010_FinishScene(void);

/* The card on the upper screen: its picture, and main's page with its text. */
extern int Ov010_ShowCard(int card);
extern void Ov010_UnpackCardPicture(void *dest, void *file);
extern int Ov010_AddCardSprites(Sprite **out, int tile, int weight);

/* The list of both, in pixels, and a window of the lower screen as large as it. */
#define LIST_LEFT 12
#define LIST_TOP 36
#define LIST_BOTTOM 187
#define LIST_HEIGHT (LIST_BOTTOM - LIST_TOP)
#define BAR_X 228
#define SCREEN_FADE FRAMES(20)
#define PAGE_FADE FRAMES(16)
#define ROW_TIME FRAMES(8)          /* to scroll by one row */
#define SOUND_BRANCH 0x56           /* a branch opens or closes */

/* The tutorial. Each function of this part belongs to the step of the scene with that name. */
extern int Ov010_InitTutorial(void);
extern int Ov010_LoadTutorialGraphics(void);
extern int Ov010_FadeTutorialIn(void);
extern int Ov010_UpdateTutorial(void);
extern int Ov010_FadeTutorialOut(void);
extern int Ov010_FinishTutorial(void);
enum { TUTORIAL_FILE_INDEX, TUTORIAL_FILE_NAME, TUTORIAL_FILE_TEXT, TUTORIAL_FILES };
extern char *gOv010_TutorialFiles[TUTORIAL_FILES];  /* '#' stands for the letter of the language */
extern char gOv010_LanguageMark[];                  /* "#" */
extern signed char gOv010_LanguageLetters[];        /* "JEGFIS" */

/* The puzzles, in the same way. */
extern int Ov010_InitPuzzles(void);
extern int Ov010_LoadPuzzleGraphics(void);
extern int Ov010_FadePuzzlesIn(void);
extern int Ov010_UpdatePuzzles(void);
extern int Ov010_FadePuzzlesOut(void);
extern int Ov010_FinishPuzzles(void);

/* Main */
extern void *Memory_AllocForGroup(int size, int align, int flags);       /* allocates */

#endif /* GAME_OV010_CORE_H_ */

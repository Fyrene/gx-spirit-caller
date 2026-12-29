/* game/ov022_core.h: overlay 22, the game over screen.
 *
 * Both backgrounds lose their colour, and on the upper screen the letters of the message grow in
 * one after the other, red at first. A white flash, then the scene waits for the B button or for
 * 900 frames. The files are in /Gameover; the table of scenes in main (gSceneTable) calls it
 * "game over". */
#ifndef GAME_OV022_CORE_H_
#define GAME_OV022_CORE_H_

#include "game/scene2d.h"
#include "cell_oam.h"

/* The letters of the message, from left to right. */
#define MESSAGE_LETTERS 13          /* "FIN DEL JUEGO", the longest */
#define SPACE -1

typedef struct {
    short letters[MESSAGE_LETTERS]; /* cells of game_over01, or SPACE */
    short length;
} Message;

enum { UPPER, LOWER };              /* the screens; the upper one has the main engine */
#define BG_COLOURS 0x100

typedef struct {
    int unk00[2];
    int fadeLength;
    int timer;                      /* down during a fade, up from 0 between them */
    SpriteList screens[2];
    AnimationControl unusedControl;
    void *animationFile;
    void *cellFile;
    u16 colours[2][BG_COLOURS];
    u16 shownColours[2][BG_COLOURS];
    PcCellParts cells[MESSAGE_LETTERS];
    int growLengths[MESSAGE_LETTERS];
    int arrivals[MESSAGE_LETTERS];
    u16 letterColours[16];
    int messageWidth;
    int unk1144[3];
    u32 coloursChanged : 1;
    u32 : 31;
} GameOver;

extern GameOver gOv022_GameOver;
extern const u16 gOv022_LetterWidths[30];           /* pixels, by cell */
extern const Message gOv022_Messages[LANGUAGES];

/* The files. */
enum {
    FILE_UPPER_BG, FILE_LOWER_BG, FILE_NONE, FILE_NCGR, FILE_NCLR, FILE_NANR, FILE_NCER, FILES
};
extern char *gOv022_GameOverFilePaths[FILES];            /* their paths */

/* A step of the scene runs once a frame and returns 1 when it is finished. */
typedef int (*Ov022Step)(void);
extern Ov022Step gOv022_GameOverSteps[];

/* The steps, in order. */
extern int Ov022_InitGameOver(void);
extern int Ov022_LoadGameOverGraphics(void);
extern int Ov022_FadeInGameOver(void);
extern int Ov022_AnimateGameOver(void);
extern int Ov022_FadeOutGameOver(void);
extern int Ov022_FinishGameOver(void);

extern void Ov022_VBlank(void);
/* Loads background "file" to a layer. useSlot2: extended palette slot 2 or 3 for BG0 and BG1.
 * If colours is not 0, it gets a copy of the palette. */
extern void Ov022_LoadBackground(int file, int layer, int useSlot2, u16 *colours);
extern void Ov022_SetBackgroundSaturation(int saturation);
extern int Ov022_AddCellSprites(SpriteManager *manager, Sprite **out, PcCellParts cell, int x, int y);

/* Colours. For the last two, countAndChange has the number of colours in the lower half and
 * 0x100 + the change in the upper half. */
extern void Ov022_Rgb555ToHsv(int rgb555, int *hue, int *saturation, int *value);
extern u16 Ov022_HsvToRgb555(int hue, int saturation, int value);
extern void Ov022_AdjustSaturation(u16 *src, u16 *dest, u32 countAndChange);
extern void Ov022_AdjustBrightness(u16 *src, u16 *dest, u32 countAndChange);

#endif /* GAME_OV022_CORE_H_ */

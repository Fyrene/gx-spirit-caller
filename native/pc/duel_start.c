#include "field_status.h"
#include "game/scene2d.h"
#include "duel_setup.h"
#include "duel_video.h"
#include "field_setup.h"
#include "card_focus.h"
#include "life_hud.h"
#include "resources.h"
#include "sound.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

extern unsigned char gOv002_DuelScene[], host_io[8192], gOv002_SmallCardCache[];
extern int gOv002_PhaseBar[], gOv002_ActionMenu[];
extern PcFieldMenu gOv002_BoardView;
extern void Ov002_LoadDuelField(void *);
extern int Ov002_InitPuzzleDuel(char *);
extern int Ov002_ChooseDuelMusic(void);
extern void G2x_SetPlaneBrightness(volatile u16 *, int, int);

_Static_assert(offsetof(SharedState, random) == 0xc38 &&
                   offsetof(SharedState, random) + sizeof(PcDuelSetup) == 0xe64,
               "EUR duel setup span");
_Static_assert(offsetof(SharedState, unkbbc) == 0xbbc, "HUD character pair");

/* EUR 020c4f20. Both indices 0 and 1 select puzzle01. */
const char *Puzzle_GetFile(int id) {
    static const char *const extra[] = {"panda", "fusion01", "ninja", "tansan",
                                        "genei", "kujira",   "inoti", "medama"};
    static char paths[50][32];
    if ((unsigned)id >= 50)
        abort();
    if (!paths[id][0]) {
        int n = id < 42 ? snprintf(paths[id], 32, "puzzle/puzzle%02d.ydq", id ? id : 1)
                        : snprintf(paths[id], 32, "puzzle/%s.ydq", extra[id - 42]);
        if (n < 0 || n >= 32)
            abort();
    }
    return paths[id];
}
static void start_puzzle(int id) {
    void *file = File_Load(Puzzle_GetFile(id), 4, 0);
    size_t size = duel_block_length(file);
    /* The line reader tests a terminating byte after the last newline. */
    char *text = malloc(size + 1);
    if (!text)
        abort();
    memcpy(text, file, size);
    text[size] = 0;
    Ov002_InitPuzzleDuel(text);
    free(text);
    Memory_FreeBlock(file);
}

int Ov002_StartDuelScene(void) {
    memcpy(&gOv002_DuelInfo, (unsigned char *)&gSharedState + offsetof(SharedState, random),
           sizeof(PcDuelSetup));
    int *state = (int *)(void *)(gOv002_DuelScene + 0xd0);
    state[0] = 0;
    if (state[1] < 4)
        state[1] = 4;
    Ov002_InitCardTextView(&gOv002_CardTextView);
    Ov002_InitDuelEffects(&gOv002_DuelEffects);
    pc_reset_board_effects();
    PcLifeHud *life = &gOv002_DuelStatus;
    Ov002_InitDuelStatus((char *)life);
    life->character[0] = gSharedState.unkbbc[0];
    life->character[1] = gSharedState.unkbbc[1];
    Ov002_LoadSmallCardBack(gOv002_SmallCardCache, life, life->character[1], life->character[0]);
    Ov002_InitDuelBanners(&gOv002_DuelBanner);
    Ov002_InitBoardView(&gOv002_BoardView);
    Ov002_InitPhaseBar(gOv002_PhaseBar);
    Ov002_InitCardInfoGraphics(&gOv002_CardInfo);
    Ov002_InitActionMenu(gOv002_ActionMenu);
    Ov002_InitDialogGraphics(pc_menu_state());
    Ov002_SetCardTextView(0);
    if (gSharedState.duelType == 3)
        start_puzzle(gSharedState.puzzle);
    else if (gSharedState.duelType == 2)
        Ov002_InitKind1Duel();
    else
        Ov002_InitDuel();
    G2x_SetPlaneBrightness((volatile u16 *)(host_io + 0x50), 63, -16);
    G2x_SetPlaneBrightness((volatile u16 *)(host_io + 0x1050), 63, -16);
    Ov002_LoadDuelField(&gOv002_BoardView);
    Ov002_StartDuelBannerMode(&gOv002_DuelBanner, 1, 0);
    pc_set_board_music(Ov002_ChooseDuelMusic());
    Sound_PlayMusic(pc_board_music(), 1, 0, -1);
    gSharedState.unk2c = 0;
    return 1;
}

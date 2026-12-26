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

extern unsigned char data_ov002_022d0f2c[], host_io[8192], data_ov002_022d1014[];
extern int data_ov002_022d1ae4[], data_ov002_022d1a9c[];
extern unsigned char data_ov002_022d1a48[];
extern PcFieldMenu data_ov002_022d1410;
extern void func_ov002_022aa7b8(void *);
extern int func_ov002_021aea7c(char *);
extern int func_ov002_02299d34(void);
extern void func_0208e2f4(volatile u16 *, int, int);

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
    func_ov002_021aea7c(text);
    free(text);
    Task_InvokeLocked(file);
}

int func_ov002_0229a7e8(void) {
    memcpy(&data_ov002_022cd73c, (unsigned char *)&gSharedState + offsetof(SharedState, random),
           sizeof(PcDuelSetup));
    int *state = (int *)(void *)(data_ov002_022d0f2c + 0xd0);
    state[0] = 0;
    if (state[1] < 4)
        state[1] = 4;
    func_ov002_022b52c4(&data_ov002_022d1b64);
    func_ov002_022b5590(&data_ov002_022d1b7c);
    pc_reset_board_effects();
    PcLifeHud *life = &data_ov002_022d1af8;
    func_ov002_022b2fbc((char *)life);
    life->character[0] = gSharedState.unkbbc[0];
    life->character[1] = gSharedState.unkbbc[1];
    func_ov002_0229d09c(data_ov002_022d1014, life, life->character[1], life->character[0]);
    func_ov002_022a37c4(&data_ov002_022d1400);
    func_ov002_022a5d28(&data_ov002_022d1410);
    func_ov002_022affe4(data_ov002_022d1ae4);
    func_ov002_022aacc0(data_ov002_022d1a48);
    func_ov002_022ae7b4(data_ov002_022d1a9c);
    func_ov002_0229f57c(pc_menu_state());
    func_ov002_0229a414(0);
    if (gSharedState.duelType == 3)
        start_puzzle(gSharedState.puzzle);
    else if (gSharedState.duelType == 2)
        func_ov002_021aea58();
    else
        func_ov002_021ae89c();
    func_0208e2f4((volatile u16 *)(host_io + 0x50), 63, -16);
    func_0208e2f4((volatile u16 *)(host_io + 0x1050), 63, -16);
    func_ov002_022aa7b8(&data_ov002_022d1410);
    func_ov002_022a57b8(&data_ov002_022d1400, 1, 0);
    pc_set_board_music(func_ov002_02299d34());
    Sound_PlayMusic(pc_board_music(), 1, 0, -1);
    gSharedState.unk2c = 0;
    return 1;
}

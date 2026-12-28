#include "duel_exit.h"
#include "duel_setup.h"
#include "duel_video.h"
#include "game/ov002_duel.h"
#include "sound.h"
#include <nitro/gx.h>
#include <stdlib.h>
#include <string.h>
extern unsigned char host_io[8192], host_palette[2048];
extern void func_0208e2f4(volatile u16 *, int, int);
extern int func_ov002_0229a98c(void);
extern char *GetSystemWork(void);
extern void SysWork_AddTime(int);
static int func_ov002_0229ab6c(void);
static int ready;

/* Four overlay 2 step relocations at EUR 022cba04..022cba10.
 * 0229ad88 advances the scene and clears the local counter. */
SceneStep data_ov002_022cba04[] = {func_ov002_0229a19c, func_ov002_0229a7e8, func_ov002_0229a98c,
                                   func_ov002_0229ab6c, NULL};
void pc_reset_duel_scene(void) {
    data_ov002_022d0f2c = (SceneState){0};
    ready = 0;
}
int pc_result_ready(void) { return ready; }

/* System work's byte at bits 16..23 in the EUR time word. Avoid
 * shifting a signed, potentially negative word as in the ARM getter. */
unsigned int SysWork_GetTime(void) { return (unsigned char)GetSystemWork()[0x8d2]; }
void SysWork_SetTime(unsigned int value) { ((unsigned char *)GetSystemWork())[0x8d2] = (unsigned char)value; }

_Static_assert(offsetof(SharedState, random) + sizeof(PcDuelSetup) == 0xe64, "duel result copy");
_Static_assert(offsetof(PcDuelSetup, trailing) == 548, "result pair");
_Static_assert(offsetof(Save, puzzlesPlayed) == 0x18b0 && offsetof(Save, puzzlesSolved) == 0x18b8,
               "EUR puzzle progress");
static int func_ov002_0229ab6c(void) {
    int count = ++data_ov002_022d0f2c.unk4;
    if (count < 16) {
        for (int i = 0; i < 2; i++)
            GXx_SetMasterBrightness_((u16 *)(host_io + i * 4096 + 0x6c), -count);
        return 0;
    }
    for (int i = 0; i < 2; i++)
        host_io[i * 4096 + 1] = 0;
    VBlank_ClearCallback();
    memset(host_palette, 0, sizeof host_palette);
    if (!pc_release_board())
        abort();
    memcpy((unsigned char *)&gSharedState + offsetof(SharedState, random), &data_ov002_022cd73c,
           sizeof(PcDuelSetup));
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    memset(host_io + 0x14, 0, 12);
    memset(host_io + 0x1010, 0, 16);
    Sound_FadeOut(0x08f00001, 0);
    Sound_FadeOut(0x08f00000, 0);
    for (int i = 0; i < 2; i++) {
        func_0208e2f4((volatile u16 *)(host_io + i * 4096 + 0x50), 0x3f, -16);
        GXx_SetMasterBrightness_((u16 *)(host_io + i * 4096 + 0x6c), 0);
    }
    if (gSharedState.duelType == 3) {
        unsigned entry = gSharedState.puzzle;
        if (entry >= 64)
            abort();
        gSave.puzzlesPlayed[entry >> 5] |= 1u << (entry & 31);
        if (gSharedState.duelResult == 1)
            gSave.puzzlesSolved[entry >> 5] |= 1u << (entry & 31);
    }
    if (!data_ov002_022cf16c.linked && data_ov002_022cf16c.duelKind != 3)
        SysWork_AddTime(data_ov002_022cf16c.turnCount << 1);
    /* This is the Scene_SetFunction(Duel_RunScene) boundary. A standalone
     * host returns the record to its caller. No campaign step is simulated. */
    ready = 1;
    return 0;
}

#include "duel_scene.h"
#include "duel_exit.h"
#include "story_scene.h"
#include "duel_setup.h"
#include <string.h>

extern int Link_GetKind(void);
extern void Duelist_AddToRecord(int id, int slot, int delta);
extern void Duelist_CountDuel(int id);
extern void SysWork_SetDuelResult(unsigned result);

/* A local duel can arrive from Janken or a selected Academy puzzle. */
int pc_academy_puzzle(void) {
    return gSharedState.duelType == 3 && pc_scene_mode() == 28 &&
           (unsigned)gSharedState.puzzle < 50 && !gSharedState.firstPlayer && !gSharedState.player;
}
int pc_local_match(void) {
    return (gSharedState.duelType == 1 || gSharedState.duelType == 2) &&
           pc_scene_mode() == 52 && gSharedState.player == 0 &&
           gSharedState.controls[0] == 0 && gSharedState.controls[1] == 1 && !Link_GetKind();
}
SceneStep pc_request_duel_overlay(void) {
    if (Link_GetKind() || (gSharedState.duelType && !pc_academy_puzzle() && !pc_local_match()) || gSharedState.duelStep != 2 ||
        (unsigned)gSharedState.player > 1 || (unsigned)gSharedState.firstPlayer > 1)
        return NULL;
    ++gSharedState.duelStep;
    return Ov002_RunDuelScene;
}

/* Duel_RunScene case 3. The enclosing scene owns Scene_ReturnToPrevious.
 * Only a final result counts the encounter and returns to the story. */
int pc_commit_duel_result(void) {
    int local = gSharedState.player;
    int match = pc_local_match();
    if (!pc_result_ready() || Link_GetKind() || (gSharedState.duelType && !match) ||
        gSharedState.duelStep != 3 || (unsigned)local > 1 ||
        gSharedState.duelResult < (match ? 0 : 1) || gSharedState.duelResult > 3)
        return 0;
    int other = gSharedState.unkbbc[1 - local];
    if ((unsigned)other > 0x5f)
        return 0;
    if (gSharedState.controls[local] != 1) {
        PcDuelSetup setup;
        memcpy(&setup, (const unsigned char *)&gSharedState + offsetof(SharedState, random),
               sizeof setup);
        int outcome = setup.trailing[0];
        if (other) {
            if (outcome < 1 || outcome > 3)
                return 0;
            Duelist_AddToRecord(other, outcome - 1, 1);
        }
        gSharedState.random = (uint16_t)gSharedState.frame;
    }
    if (!gSharedState.duelResult) {
        /* EUR b90 is the round index, followed by two independent scores. */
        u32 round;
        memcpy(&round, &gSharedState.gameNumber, sizeof round);
        ++round;
        memcpy(&gSharedState.gameNumber, &round, sizeof round);
        if (round >= 3 || gSharedState.timeLimit == 0)
            gSharedState.duelType = 2;
        gSharedState.duelStep = 4;
        return 1;
    }
    gSharedState.duelStep = 0;
    if (other)
        Duelist_CountDuel(other);
    SysWork_SetDuelResult(gSharedState.duelResult - 1);
    return 1;
}

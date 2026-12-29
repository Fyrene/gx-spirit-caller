#include "game/ov002_duel.h"

extern struct { char _pad0[8]; int f8; } gOv002_DuelInfo;

struct Cd968Bit0 {
    char _pad[0x300];
    unsigned int b0 : 1;
};
extern struct Cd968Bit0 gOv002_LinkBuffer;

extern int gOv002_PlayerTypes[];

extern int Ov002_IsAtEndOfStoredCommandsStub(void);
extern int Ov002_IsPromptBusy(void);
extern int Ov002_RunFieldSelectionScreen(void);
extern int Ov002_RunPlayerRequest(void);
extern int Ov002_RunSummon(void);
extern int Ov002_RunSelectedAction(void);
extern int Ov002_RunChainsAndEvents(void);
extern int Ov002_DecideDuelWinner(void);
extern int Ov002_RunRemoteTurn(void);
extern int Ov002_RunTurnStep(void);

/* Ov002_RunDuelPlayStep: early-out gate (cd73c.f8==3 tail-calls cd54;
 * cd0c/e0/cd968-bit0 gate returns 1) followed by a 6-way "first nonzero
 * wins" probe chain (ae7a8/b1254/a928/9b84/b141c/e73a4), which latches
 * gOv002_Duel.idle with whether the whole chain failed. On success, one more
 * probe (b04c8) can still short-circuit to 1; otherwise dispatches on
 * the cd744 flag table (indexed by the cec value cached at entry). */
int Ov002_RunDuelPlayStep(void) {
    int r;
    int cd73c_f8 = gOv002_DuelInfo.f8;
    int cec = gOv002_Duel.turnPlayer;

    if (cd73c_f8 == 3) {
        return Ov002_IsAtEndOfStoredCommandsStub();
    }

    if (gOv002_Duel.linked != 0) {
        if (gOv002_LinkBuffer.b0) {
            goto return_one;
        }
    }
    if (gOv002_Duel.over != 0) {
        goto return_one;
    }
    goto chain;

return_one:
    return 1;

chain:
    r = Ov002_IsPromptBusy();
    if (r == 0) r = Ov002_RunFieldSelectionScreen();
    if (r == 0) r = Ov002_RunPlayerRequest();
    if (r == 0) r = Ov002_RunSummon();
    if (r == 0) r = Ov002_RunSelectedAction();
    if (r == 0) r = Ov002_RunChainsAndEvents();

    gOv002_Duel.idle = (r == 0);
    if (r != 0) {
        return 0;
    }

    if (Ov002_DecideDuelWinner() != 0) {
        return 1;
    }

    if (gOv002_PlayerTypes[cec] == 2) {
        Ov002_RunRemoteTurn();
    } else {
        Ov002_RunTurnStep();
    }
    return 0;
}

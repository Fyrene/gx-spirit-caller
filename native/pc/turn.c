/* Probe order of src/overlay002/Ov002_RunDuelPlayStep.c. Keep the
 * existing callers until their symbol names have been recovered. */
#include "duel.h"
#include "outcome.h"
#include "duel_commands.h"
#include <stdio.h>
#include <stdlib.h>

extern int Ov002_IsAtEndOfStoredCommandsStub(void);
extern int Ov002_IsPromptBusy(void);
extern int Ov002_RunFieldSelectionScreen(void);
extern int Ov002_RunPlayerRequest(void);
extern int Ov002_RunSummon(void);
extern int Ov002_RunSelectedAction(void);
extern int Ov002_RunChainsAndEvents(void);

TurnResult pc_turn_gate(Ov002Duel *duel, int mode, int busy, const int controllers[2])
{
    if (mode == 3)
        return Ov002_IsAtEndOfStoredCommandsStub() ? TURN_COMPLETE : TURN_WAITING;
    if ((duel->linked && busy) || duel->over)
        return TURN_COMPLETE;

    int waiting = Ov002_IsPromptBusy() || Ov002_RunFieldSelectionScreen()
               || Ov002_RunPlayerRequest() || Ov002_RunSummon()
               || Ov002_RunSelectedAction() || Ov002_RunChainsAndEvents();
    duel->idle = !waiting;
    if (waiting)
        return TURN_WAITING;
    if (Ov002_DecideDuelWinner())
        return TURN_COMPLETE;
    return controllers[duel->turnPlayer] == 2 ? TURN_REMOTE : TURN_LOCAL;
}

/* 021b08a8. Only the sentinel after the six phases ends the turn. */
int pc_run_phase(Ov002Duel *duel, const TurnAction phases[6], TurnAction last_turn)
{
    if (Ov002_SlotHasEffect(duel->turnPlayer, 11, 0x151e)) {
        if (!last_turn) {
            fputs("Unbound Last Turn 022663cc\n", stderr);
            abort();
        }
        if (!last_turn()) return 0;
    }
    if (duel->turnStep == 6) return 1;
    if ((unsigned)duel->turnStep >= 6 || !phases[duel->turnStep]) {
        fprintf(stderr, "Unbound turn phase %d\n", duel->turnStep);
        abort();
    }
    if (phases[duel->turnStep]()) {
        duel->stepState = 0;
        ++duel->turnStep;
    }
    return 0;
}

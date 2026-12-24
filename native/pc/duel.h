#ifndef GX_PC_DUEL_H
#define GX_PC_DUEL_H
#include "game/ov002_duel.h"

typedef enum { TURN_WAITING, TURN_COMPLETE, TURN_LOCAL, TURN_REMOTE } TurnResult;
TurnResult pc_turn_gate(Ov002Duel *duel, int mode, int busy, const int controllers[2]);
typedef int (*TurnAction)(void);
int pc_run_phase(Ov002Duel *duel, const TurnAction phases[6], TurnAction last_turn);
void pc_select_card(Ov002Duel *duel, int player, int area, int index,
                    int action, Ov002CardWord card, int effective_id);
int pc_draw_phase(Ov002Duel *duel, const int controllers[2], int *pending);
void pc_draw_selection(Ov002Duel *duel);
#endif

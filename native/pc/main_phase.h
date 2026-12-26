#ifndef GX_PC_MAIN_PHASE_H
#define GX_PC_MAIN_PHASE_H
#include "standby.h"
#include "fits/fits.h"

typedef struct {
    int (*computer_turn)(void);
    int (*phase_menu)(int mask);
    int (*battle_step)(int player);
} MainPhaseActions;

typedef struct { u32 words[6]; } ReactionCard;
typedef struct {
    int local;
    struct PcTrigger *source;
    PcFit *slot_filter;
    ReactionCard *previous;
    TargetFilter filter;
} ZoneContext;

int pc_main_phase(const int controllers[2], const MainPhaseActions *actions);
int pc_zone_actions(int player, int area, unsigned index, const ZoneContext *context);
#endif

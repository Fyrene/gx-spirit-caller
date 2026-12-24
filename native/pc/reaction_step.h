#ifndef GX_PC_REACTION_STEP_H
#define GX_PC_REACTION_STEP_H
#include "reaction.h"

/* Calls across the AI, panel, and card-action boundaries of 022465d4.
 * An unavailable operation is a hard failure only if actually requested. */
typedef struct {
    int (*ai_choice)(int player, void *context);
    void (*open_message)(const char *text, int options);
    void (*open_list)(int player, int phase, int card, int area);
    void (*use_monster)(int);
    void (*use_spell)(int, int, void *);
    void (*use_pile)(int, int, int);
    void (*use_slot)(int);
} PcReactionActions;

int pc_reaction_step(PcReactions *q, int local, int battle, int panel,
                     const int controllers[2], unsigned char *link_flags,
                     const PcReactionActions *actions);
int pc_offer_message(int preference, unsigned options);
#endif
